"""Generic maspsx adapter: declared extern sizes inform GP decisions.

The pinned checkout is imported unchanged. The opt-in --pic-local-jumps flag
assembles compiler-generated jumps to local labels as PC-relative branches
for position-independent BNR code.
The opt-in --pic-local-calls=NAME[,NAME...] flag assembles named local calls
as PC-relative branches with link. The BNR matcher supplies their bindings.
The opt-in --module-byte-loads=NAME[,NAME...] flag relocates direct unsigned
byte loads into the BNR module. The native loader uses S7 for the base and
leaves the original HI16 slot empty (also used by SF2's module-base mode).
The opt-in --module-byte-stores=NAME[,NAME...] flag applies the matching
store relocation to a declared byte within the same BNR data interval.
The opt-in --module-word-references=NAME[,NAME...] flag relocates direct
word loads and stores, or addresses formed with la, to the same module base.
The opt-in --module-indexed-references=NAME[,NAME...] flag relocates indexed
loads and stores (op r,NAME(b) or op r,NAME+N(b)) to the module base the way the
native code does: addu $at,$23,b; op r,%gp_rel(NAME)($at); nop (the HI16 slot moves
after the access, as in SF2's --module-base-symbols indexed form).
The opt-in --absolute-externs=NAME[,NAME...] flag drops the .extern size of
those symbols (989snd reaches other modules' small globals with lui).
The opt-in --mfhi-load-hazard flag keeps ASPSX's nop between mflo/mfhi, a
register-based load and the next mult/div (port of SF2 63ffd5f).
The opt-in --gp-store-load-hazard flag keeps ASPSX's load-delay nop between a
load and a store of the loaded register to a small (GP) extern: GNU as makes
that store GP-relative, so pinned maspsx sees an $at macro and emits no nop.
The opt-in --gas-reorder flag (port of SF2's adapter, SDK objects only) hands a whole
standalone assembler invocation to GNU as in reorder mode, keeping PsyQ's MOVE expansion.
The opt-in --gas-indexed-loads flag delegates symbolic indexed integer loads to GNU as
(its temporary-register choice), and --unaligned-load-delay gives ULW/USW the load/store
delay analysis of LWR/SWL (GCC 2.8.1 packed fields). Ported from SF2 claude-main tools/maspsx_adapter.py.
The opt-in --module-base-symbols=NAME[,NAME...] flag is the SF2 adapter's generic module-base
mode (ported unchanged for remnant BNR modules): every absolute HI16/LO16 use of a listed module
symbol becomes $s7-relative ('lw r,SYM' -> 'nop; lw r,%gp_rel(SYM)($23)', indexed forms ->
'addu $at,$23,b; op r,%gp_rel(SYM)($at); nop', 'la r,SYM' -> 'addu r,$23,$0; addiu r,r,%gp_rel(SYM)').
"""
from pathlib import Path
import re,runpy,subprocess,sys
ROOT=Path(__file__).resolve().parents[1]
TOOL=ROOT/'local/toolchain/maspsx'
sys.path.insert(0,str(TOOL))
import maspsx

ABSOLUTE_EXTERNS=()
MFHI_LOAD_HAZARD=False
GP_STORE_LOAD_HAZARD=False
PIC_LOCAL_JUMPS=False
PIC_LOCAL_CALLS=()
MODULE_BYTE_LOADS=()
MODULE_BYTE_STORES=()
MODULE_WORD_REFERENCES=()
MODULE_INDEXED_REFERENCES=()
GAS_INDEXED_LOADS=False
MODULE_BASE_SYMBOLS=()
MODULE_BASE_REGISTER='$23'


def relocate_module_reference(line, result):
    """Keep the two instruction slots and any scheduled load delays."""
    text = maspsx.strip_comments(line).strip()
    match = re.fullmatch(r'(lbu|sb|lw|sw|la)\s+(\$[0-9]+),([A-Za-z_]\w*)', text)
    if not match:
        return result
    op, register, symbol = match.groups()
    allowed = {'lbu': MODULE_BYTE_LOADS, 'sb': MODULE_BYTE_STORES}.get(op, MODULE_WORD_REFERENCES)
    if symbol not in allowed:
        return result
    instructions = [maspsx.strip_comments(item).strip() for item in result]
    if instructions.count(text) != 1 or register == '$23':
        raise ValueError('Unsupported BNR module reference: ' + text)
    index = instructions.index(text)
    if op == 'la':
        replacement = [f'addu\t{register},$23,$0', f'addiu\t{register},{register},%gp_rel({symbol})']
    else:
        replacement = ['nop', f'{op}\t{register},%gp_rel({symbol})($23)']
    return [*result[:index], *replacement, *result[index+1:]]


def relocate_module_indexed(line, result):
    """Port of the indexed branch of SF2's module-base rewrite (keeps the word count)."""
    text = maspsx.strip_comments(line).strip()
    match = re.fullmatch(r'(lw|sw|lh|lhu|sh|lb|lbu|sb)\s+(\$[0-9]+),([A-Za-z_]\w*)(\+[0-9]+)?\((\$[0-9]+)\)', text)
    if not match or match[3] not in MODULE_INDEXED_REFERENCES:
        return result
    op, dest, name, addend, index = match.groups()
    symbol = name + (addend or '')
    base = '$23'
    if dest == base or index == base:
        raise ValueError('Unsupported BNR indexed module reference: ' + text)
    stripped = [maspsx.strip_comments(item).strip() for item in result]
    if op in maspsx.store_mnemonics and stripped.count(text) == 1:
        out = []
        for item, t in zip(result, stripped):
            if t == text:
                out += ['.set\tnoat', f'addu\t$at,{base},{index}', f'{op}\t{dest},%gp_rel({symbol})($at)',
                        'nop', '.set\tat']
            else:
                out.append(item)
        return out
    lui = f'lui\t$at,%hi({symbol})'; addu = f'addu\t$at,$at,{index}'
    access = f'{op}\t{dest},%lo({symbol})($at)'
    if stripped.count(lui) != 1 or stripped.count(addu) != 1 or stripped.count(access) != 1:
        raise ValueError('Unexpected maspsx expansion for: ' + text)
    out = []
    for item, t in zip(result, stripped):
        if t == lui:
            continue
        if t == addu:
            out.append(f'addu\t$at,{base},{index}')
        elif t == access:
            out.append(f'{op}\t{dest},%gp_rel({symbol})($at)')
            following = [x for x in stripped[stripped.index(access) + 1:] if x and x != '.set\tat']
            if op not in maspsx.load_mnemonics or following != ['nop']:
                out.append('nop')
        else:
            out.append(item)
    return out


# Port of SF2 claude-main tools/maspsx_adapter.py module_base_rewrite (remnant BNR modules).
def module_base_rewrite(line,res):
    """Rewrite maspsx's output for one gcc line that references a module symbol."""
    text=maspsx.strip_comments(line).strip()
    pieces=text.split(None,1)
    op=pieces[0] if pieces else ''
    operand_re=r'(?:'+'|'.join(map(re.escape,MODULE_BASE_SYMBOLS))+r')(?:\+[0-9]+)?'
    base=MODULE_BASE_REGISTER
    if op=='la':
        m=re.fullmatch(r'(\$\w+),('+operand_re+r')',pieces[1])
        if not m or [maspsx.strip_comments(r).strip() for r in res].count(text)!=1:
            raise ValueError('Unsupported module-base address form: '+text)
        out=[]
        for r in res:
            if maspsx.strip_comments(r).strip()==text:
                out+=[f'addu\t{m[1]},{base},$0  # adapter: module base',
                      f'addiu\t{m[1]},{m[1]},%gp_rel({m[2]})']
            else: out.append(r)
        return out
    if op in maspsx.load_mnemonics or op in maspsx.store_mnemonics:
        m=re.fullmatch(r'(\$\w+),('+operand_re+r')(?:\((\$\w+)\))?',pieces[1])
        if not m:
            raise ValueError('Unsupported module-base access form: '+text)
        dest,operand,index=m[1],m[2],m[3]
        stripped=[maspsx.strip_comments(r).strip() for r in res]
        if index is None:
            if stripped.count(text)!=1:
                raise ValueError('Unexpected maspsx output for: '+text)
            out=[]
            for r,t in zip(res,stripped):
                if t==text:
                    out+=['nop  # adapter: module base (HI16 slot)',
                          f'{op}\t{dest},%gp_rel({operand})({base})']
                else: out.append(r)
            return out
        if op in maspsx.store_mnemonics and stripped.count(text)==1:
            # maspsx passes indexed stores through unexpanded; give them the load path's form.
            out=[]
            for r,t in zip(res,stripped):
                if t==text:
                    out+=['.set\tnoat',
                          f'addu\t$at,{base},{index}  # adapter: module base',
                          f'{op}\t{dest},%gp_rel({operand})($at)',
                          'nop  # adapter: module base (HI16 slot)',
                          '.set\tat']
                else: out.append(r)
            return out
        lui=f'lui\t$at,%hi({operand})'; addu=f'addu\t$at,$at,{index}'
        access=f'{op}\t{dest},%lo({operand})($at)'
        if stripped.count(lui)!=1 or stripped.count(addu)!=1 or stripped.count(access)!=1:
            raise ValueError('Unexpected maspsx expansion for: '+text)
        out=[]
        for r,t in zip(res,stripped):
            if t==lui: continue
            if t==addu: out.append(f'addu\t$at,{base},{index}  # adapter: module base')
            elif t==access:
                out.append(f'{op}\t{dest},%gp_rel({operand})($at)')
                # maspsx may already have inserted the load delay for a dependent
                # instruction. Reuse that slot only when no label intervenes.
                following = [x for x in stripped[stripped.index(access)+1:] if x and x != '.set\tat']
                if op not in maspsx.load_mnemonics or following != ['nop']:
                    out.append('nop  # adapter: module base (HI16 slot)')
            else: out.append(r)
        return out
    raise ValueError('Unsupported module-base symbol use: '+text)


def gas_indexed_load(line,res):
    """Delegate symbolic indexed integer loads to GNU as, keeping load delays (SF2 port)."""
    text=maspsx.strip_comments(line).strip()
    m=re.fullmatch(r'(lb|lbu|lh|lhu|lw)\s+(\$\d+),([A-Za-z_.$][\w.$]*(?:\+-?\d+)?)\((\$\d+)\)',text)
    if not m:
        return res
    op,dest,symbol,index=m.groups()
    expansion=['# EXPAND_AT START','.set\tnoat',f'lui\t$at,%hi({symbol})',
               f'addu\t$at,$at,{index}',f'{op}\t{dest},%lo({symbol})($at)',
               '.set\tat','# EXPAND_AT END']
    if res[:len(expansion)] != expansion:
        raise ValueError('Unexpected indexed load expansion: '+text)
    return [line]+res[len(expansion):]


def gas_reorder(args):
    """SDK objects assembled by GNU as in reorder mode; PsyQ MOVE expansion kept (SF2 port)."""
    if len(args) != 5 or args[:4] != [
            '--aspsx-version=2.77', '--run-assembler', '--gas-reorder', '-o']:
        raise ValueError("GNU reorder mode requires a standalone assembler invocation")
    source = re.sub(
        r'(?m)^([ \t]*)move[ \t]+(\$\w+),[ \t]*(\$\w+)(?=[ \t]*(?:#|$))',
        r'\1addu\t\2,\3,$0', sys.stdin.read())
    subprocess.run(['mipsel-linux-gnu-as', '-EL', '-G0', '-O2', '-march=r3000',
                    '-mabi=32', '-o', args[-1]], input=source, text=True, check=True)


class ExternAwareProcessor(maspsx.MaspsxProcessor):
    def process_line(self, line):
        res=super().process_line(line)
        if GAS_INDEXED_LOADS:
            res=gas_indexed_load(line,res)
        if MODULE_BASE_SYMBOLS:
            text=maspsx.strip_comments(line).strip()
            if (text and not text.startswith('.') and not text.endswith(':') and re.search(
                    r'(?<![A-Za-z_0-9.$])(?:'+'|'.join(map(re.escape,MODULE_BASE_SYMBOLS))
                    +r')(?![A-Za-z_0-9.$])',text)):
                res=module_base_rewrite(line,res)
        if MODULE_BYTE_LOADS or MODULE_BYTE_STORES or MODULE_WORD_REFERENCES:
            res=relocate_module_reference(line,res)
        if MODULE_INDEXED_REFERENCES:
            res=relocate_module_indexed(line,res)
        if GP_STORE_LOAD_HAZARD:
            text=maspsx.strip_comments(line).strip()
            match=re.fullmatch(r'(\w+)\s+(\$\w+),.*',text)
            if match and match[1] in maspsx.load_mnemonics and res and not any(
                    maspsx.strip_comments(r).strip()=='nop' for r in res):
                after=maspsx.strip_comments(self.get_next_instruction(skip=0,ignore_nop=True,ignore_set=True)).strip()
                store=re.fullmatch(r'(\w+)\s+(\$\w+),([A-Za-z_.$][A-Za-z_0-9.$]*)',after)
                if (store and store[1] in maspsx.store_mnemonics and store[2]==match[2]
                        and store[3] in getattr(self,'_adapter_small',())):
                    res=res+['nop  # adapter: load, small-extern store hazard']
        if not MFHI_LOAD_HAZARD:
            return res
        text=maspsx.strip_comments(line).strip()
        op=text.split('\t')[0] if text else ''
        if not op or op.startswith('.') or op.endswith(':'):
            return res
        previous=getattr(self,'_adapter_previous_op','')
        self._adapter_previous_op=op
        # ASPSX keeps two instructions between mflo/mfhi and the next mult/div
        # even when the one instruction in between is a register-based load;
        # pinned maspsx leaves that case to its load handling and emits no nop.
        if (previous in ('mflo','mfhi') and op in maspsx.load_mnemonics
                and re.search(r'\t\$\w+,-?\d*\(\$\w+\)$',text) and res
                and any(maspsx.strip_comments(r).strip()==text for r in res)
                and not any(maspsx.strip_comments(r).strip()=='nop' for r in res)):
            after=self.get_next_instruction(skip=0,ignore_nop=True,ignore_set=True)
            if any(after.startswith(x) for x in ('mult\t','multu\t','div\t','divu\t')):
                res=res+['nop  # adapter: mflo/mfhi, load, mult/div hazard']
        return res

    def preprocess_lines(self):
        if PIC_LOCAL_JUMPS:
            labels = {match[1] for line in self.lines
                      if (match := re.fullmatch(r"\s*(\$L[0-9]+):\s*", line))}
            for i, line in enumerate(self.lines):
                match = re.fullmatch(r"(\s*)j\s+(\$L[0-9]+)\s*", line)
                if match and match[2] in labels:
                    self.lines[i] = f"{match[1]}bgez\t$0,{match[2]}"
        if PIC_LOCAL_CALLS:
            seen = set()
            for i, line in enumerate(self.lines):
                match = re.fullmatch(r"(\s*)jal\s+(\w+)\s*", line)
                if match and match[2] in PIC_LOCAL_CALLS:
                    self.lines[i] = f"{match[1]}bal\t{match[2]}"
                    seen.add(match[2])
            if seen != set(PIC_LOCAL_CALLS):
                raise ValueError("Missing BNR local calls: " + ", ".join(sorted(set(PIC_LOCAL_CALLS) - seen)))
        if ABSOLUTE_EXTERNS:
            # Symbols that the original module reached with absolute (lui)
            # addressing although the compiler saw a small extern: drop their
            # size directive so neither GP selection nor GNU as treats them as small.
            self.lines=[line for line in self.lines if not re.fullmatch(
                r'\s*\.extern\s+('+'|'.join(map(re.escape,ABSOLUTE_EXTERNS))+r')\s*,.*',
                line.split('#',1)[0].rstrip())]
        if GP_STORE_LOAD_HAZARD:
            # GNU as (default -G 8) makes these stores GP-relative.
            self._adapter_small={m[1] for line in self.lines if (m:=re.fullmatch(
                r'\.extern\s+([A-Za-z_.$][A-Za-z_0-9.$]*)\s*,\s*([1-8])\s*',line.split('#',1)[0].strip()))}
        super().preprocess_lines()
        # The CLI otherwise appends a trailing-G0 for GNU as. Do not enable
        # extern GP selection when the effective backend threshold is zero.
        if '--dont-force-G0' not in sys.argv or not self.gp_allow:
            return
        externs={}
        for line in self.lines:
            text=line.split('#',1)[0].strip()
            match=re.fullmatch(r'\.extern\s+([A-Za-z_.$][A-Za-z_0-9.$]*)\s*,\s*(0[xX][0-9a-fA-F]+|[0-9]+)\s*',text)
            if not match:
                if text.startswith('.extern') and ',' in text:
                    raise ValueError('Unsupported extern-size expression: '+text)
                continue
            symbol=match[1]
            size=int(match[2],16 if match[2].lower().startswith('0x') else 10)
            if symbol in externs and externs[symbol]!=size:
                raise ValueError('Conflicting extern sizes: '+symbol)
            externs[symbol]=size
        for symbol,size in externs.items():
            if 0<size<=self.sdata_limit and self.gp_allow:
                for definitions in [self.sdata_entries,self.sbss_entries]:
                    if symbol in definitions and definitions[symbol]!=size:
                        raise ValueError('Extern/definition size conflict: '+symbol)
                self.sdata_entries.setdefault(symbol,size)
        # Pinned _uses_gp understands symbol+N and symbol+-N, but not symbol-N.
        # Fail closed for that unresolved small-extern shape, rather than
        # silently emitting a store with the same load-delay defect.
        small={symbol for symbol,size in externs.items() if 0<size<=self.sdata_limit}
        for line in self.lines:
            text=maspsx.strip_comments(line)
            pieces=text.split(None,1)
            if len(pieces)!=2 or pieces[0] not in (*maspsx.load_mnemonics,*maspsx.store_mnemonics,'la'):
                continue
            # Preserve the lexical operand: whitespace/minus forms can evade
            # the pinned parser's basename lookup even when GNU as accepts them.
            if ',' not in pieces[1]:continue
            operand=pieces[1].split(',',1)[1].strip()
            for symbol in small:
                match=re.match(r'^'+re.escape(symbol)+r'(?![A-Za-z_0-9.$])(.*)$',operand)
                if not match:continue
                suffix=match[1]
                if suffix.lstrip().startswith('-'):
                    raise ValueError('Unsupported small-extern minus form: '+operand)
                if suffix and not re.fullmatch(r'\+-?[0-9]+',suffix):
                    raise ValueError('Unsupported small-extern operand form: '+operand)

def main():
    if '--gas-reorder' in sys.argv:
        return gas_reorder(sys.argv[1:])
    global GAS_INDEXED_LOADS,MODULE_BASE_SYMBOLS
    for arg in list(sys.argv):
        if arg.startswith('--module-base-symbols='):
            sys.argv.remove(arg)
            names=tuple(arg.split('=',1)[1].split(','))
            if MODULE_BASE_SYMBOLS or len(set(names)) != len(names) or not all(
                    re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',name) for name in names):
                raise ValueError('Invalid --module-base-symbols name list: '+arg)
            MODULE_BASE_SYMBOLS=names
    if '--gas-indexed-loads' in sys.argv:
        sys.argv.remove('--gas-indexed-loads')
        GAS_INDEXED_LOADS=True
    if '--unaligned-load-delay' in sys.argv:
        sys.argv.remove('--unaligned-load-delay')
        maspsx.load_mnemonics.add('ulw')
        maspsx.store_mnemonics.add('usw')
    global ABSOLUTE_EXTERNS,MFHI_LOAD_HAZARD,GP_STORE_LOAD_HAZARD,PIC_LOCAL_JUMPS,PIC_LOCAL_CALLS,MODULE_BYTE_LOADS,MODULE_BYTE_STORES,MODULE_WORD_REFERENCES,MODULE_INDEXED_REFERENCES
    if '--pic-local-jumps' in sys.argv:
        sys.argv.remove('--pic-local-jumps')
        PIC_LOCAL_JUMPS=True
    if '--mfhi-load-hazard' in sys.argv:
        sys.argv.remove('--mfhi-load-hazard')
        MFHI_LOAD_HAZARD=True
    if '--gp-store-load-hazard' in sys.argv:
        sys.argv.remove('--gp-store-load-hazard')
        GP_STORE_LOAD_HAZARD=True
    for arg in list(sys.argv):
        if arg.startswith(('--module-byte-loads=', '--module-byte-stores=', '--module-word-references=')):
            sys.argv.remove(arg)
            names=tuple(arg.split('=',1)[1].split(','))
            byte_loads = arg.startswith('--module-byte-loads=')
            byte_stores = arg.startswith('--module-byte-stores=')
            existing = (MODULE_BYTE_LOADS if byte_loads else
                        MODULE_BYTE_STORES if byte_stores else MODULE_WORD_REFERENCES)
            if existing or len(set(names)) != len(names) or not all(
                    re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',name) for name in names):
                raise ValueError('Invalid BNR module symbol list: '+arg)
            if byte_loads:
                MODULE_BYTE_LOADS=names
            elif byte_stores:
                MODULE_BYTE_STORES=names
            else:
                MODULE_WORD_REFERENCES=names
        if arg.startswith('--module-indexed-references='):
            sys.argv.remove(arg)
            names=tuple(arg.split('=',1)[1].split(','))
            if MODULE_INDEXED_REFERENCES or len(set(names)) != len(names) or not all(
                    re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',name) for name in names):
                raise ValueError('Invalid BNR module symbol list: '+arg)
            MODULE_INDEXED_REFERENCES=names
        if arg.startswith('--pic-local-calls='):
            sys.argv.remove(arg)
            names=tuple(arg.split('=',1)[1].split(','))
            if PIC_LOCAL_CALLS or len(set(names)) != len(names) or not all(
                    re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',name) for name in names):
                raise ValueError('Invalid --pic-local-calls name list: '+arg)
            PIC_LOCAL_CALLS=names
            maspsx.jump_mnemonics.add("bal")
        if arg.startswith('--absolute-externs='):
            sys.argv.remove(arg)
            names=tuple(arg.split('=',1)[1].split(','))
            if not all(re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',name) for name in names):
                raise ValueError('Invalid --absolute-externs name list: '+arg)
            ABSOLUTE_EXTERNS=names
    maspsx.MaspsxProcessor=ExternAwareProcessor
    runpy.run_path(str(TOOL/'maspsx.py'),run_name='__main__')

if __name__=='__main__':main()
