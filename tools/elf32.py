"""Minimal ELF32 little-endian MIPS helpers for local matching artifacts.

Game bytes are accepted only as inputs and written to ignored local outputs.
No third-party ELF Python dependency is needed.
"""
import struct
from pathlib import Path


def read_elf(path):
    data = Path(path).read_bytes()
    if data[:6] != b'\x7fELF\x01\x01':
        raise ValueError('Expected ELF32 little-endian object')
    header = struct.unpack_from('<HHIIIIIHHHHHH', data, 16)
    if header[1] != 8:
        raise ValueError('Expected a MIPS ELF object')
    shoff, shsize, count, strings_index = header[5], header[10], header[11], header[12]
    sections = [struct.unpack_from('<IIIIIIIIII', data, shoff + i * shsize) for i in range(count)]

    def blob(section):
        return data[section[4]:section[4] + section[5]]

    def string(table, offset):
        return table[offset:table.find(b'\0', offset)].decode('utf-8')

    section_names = blob(sections[strings_index])
    result = []
    for section in sections:
        result.append(dict(name=string(section_names, section[0]), type=section[1], flags=section[2], address=section[3],
                           data=blob(section), size=section[5], link=section[6], entry_size=section[9]))
    symbols = []
    for section in result:
        if section['type'] != 2:
            continue
        strings = result[section['link']]['data']
        for offset in range(0, section['size'], section['entry_size']):
            name, value, size, info, other, index = struct.unpack_from('<IIIBBH', section['data'], offset)
            symbols.append(dict(name=string(strings, name), value=value, size=size, type=info & 15, binding=info >> 4, section=index))
    return dict(type=header[0], sections=result, symbols=symbols)


def function_bytes(path, name):
    elf = read_elf(path)
    matches = [s for s in elf['symbols'] if s['name'] == name and s['type'] == 2]
    if len(matches) != 1:
        raise ValueError(f'Expected one ELF function {name}')
    symbol = matches[0]
    if not 0 < symbol['section'] < len(elf['sections']):
        raise ValueError(f'{name}: function must belong to a code section, not an absolute/undefined symbol')
    section = elf['sections'][symbol['section']]
    offset = symbol['value'] - section['address'] if elf['type'] == 2 else symbol['value']
    if not section['flags'] & 4 or offset < 0 or symbol['size'] <= 0 or offset + symbol['size'] > section['size']:
        raise ValueError(f'{name}: function bytes lie outside its code section')
    return section['data'][offset:offset + symbol['size']]


def write_text_elf(path, code, address, function=None, functions=None, *, relocatable=False,
                   relocations=(), labels=()):
    """Wrap local code with one function or multiple (name, offset, size) entries."""
    if relocatable and address:
        raise ValueError('Relocatable text must use section-relative offsets')
    if relocations and not relocatable:
        raise ValueError('Text relocations require an ET_REL object')
    if function is not None and functions is not None:
        raise ValueError('Choose one function or a symbol inventory')
    entries = [(function, 0, len(code))] if function else (functions or [])
    names = b'\0.text\0.symtab\0.strtab\0.shstrtab\0'
    strings = b'\0'
    symbols = bytes(16) + struct.pack('<IIIBBH', 0, address, 0, 3, 0, 1)
    seen, previous_end = set(), 0
    for name, offset, size in entries:
        if name in seen or offset < previous_end or size <= 0 or offset + size > len(code):
            raise ValueError('Duplicate, overlapping or out-of-range ELF symbols')
        symbols += struct.pack('<IIIBBH', len(strings), address + offset, size, 0x12, 0, 1)
        strings += name.encode('ascii') + b'\0'
        seen.add(name)
        previous_end = offset + size
    for name, offset in labels:
        if name in seen or offset % 4 or not 0 <= offset < len(code):
            raise ValueError('Duplicate or invalid text label')
        symbols += struct.pack('<IIIBBH', len(strings), address + offset, 0, 0x10, 0, 1)
        strings += name.encode('ascii') + b'\0'
        seen.add(name)
    rel = bytearray()
    if relocations:
        indices = {name: i for i, (name, _, _) in enumerate(entries, 2)}
        indices.update({name: i for i, (name, _) in enumerate(labels, 2 + len(entries))})
        occupied = set()
        for offset, kind, name in relocations:
            if (offset in occupied or offset % 4 or not 0 <= offset <= len(code) - 4
                    or kind not in (4, 5, 6)):
                raise ValueError('Invalid MIPS text relocation')
            occupied.add(offset)
            if name not in indices:
                indices[name] = len(symbols) // 16
                symbols += struct.pack('<IIIBBH', len(strings), 0, 0, 0x10, 0, 0)
                strings += name.encode('ascii') + b'\0'
            rel.extend(struct.pack('<II', offset, indices[name] << 8 | kind))
        rel_name = len(names)
        names += b'.rel.text\0'
    payloads = [bytes(), code, symbols, strings, names]
    if rel:
        payloads.append(rel)
    offsets, data = [0], bytearray(bytes(52))
    for payload in payloads[1:]:
        while len(data) % 4:
            data.append(0)
        offsets.append(len(data))
        data.extend(payload)
    while len(data) % 4:
        data.append(0)
    shoff = len(data)
    sections = [bytes(40),
                struct.pack('<10I', 1, 1, 6, address, offsets[1], len(code), 0, 0, 4, 0),
                struct.pack('<10I', 7, 2, 0, 0, offsets[2], len(symbols), 3, 2, 4, 16),
                struct.pack('<10I', 15, 3, 0, 0, offsets[3], len(strings), 0, 0, 1, 0),
                struct.pack('<10I', 23, 3, 0, 0, offsets[4], len(names), 0, 0, 1, 0)]
    if rel:
        sections.append(struct.pack('<10I', rel_name, 9, 0x40, 0, offsets[5], len(rel), 2, 1, 4, 8))
    data.extend(b''.join(sections))
    ident = b'\x7fELF\x01\x01\x01' + bytes(9)
    data[:52] = ident + struct.pack('<HHIIIIIHHHHHH', 1 if relocatable else 2, 8, 1,
                                    address, 0, shoff, 0x1001, 52, 0, 0, 40, len(sections), 4)
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_bytes(data)


def write_data_elf(path, payload, symbol='Data', *, relocations=()):
    """Wrap a verified local byte range as ELF .data with one object symbol."""
    names = b'\0.data\0.symtab\0.strtab\0.shstrtab\0'
    strings = b'\0' + symbol.encode('ascii') + b'\0'
    symbols = (bytes(16)
               + struct.pack('<IIIBBH', 0, 0, 0, 3, 0, 1)
               + struct.pack('<IIIBBH', 1, 0, len(payload), 0x11, 0, 1))
    rel = bytearray()
    refs, occupied = {}, set()
    for offset, name in relocations:
        if (not name or name == symbol or offset in occupied or offset % 4
                or not 0 <= offset <= len(payload) - 4):
            raise ValueError('Invalid MIPS data relocation')
        occupied.add(offset)
        if name not in refs:
            refs[name] = len(symbols) // 16
            symbols += struct.pack('<IIIBBH', len(strings), 0, 0, 0x10, 0, 0)
            strings += name.encode('ascii') + b'\0'
        rel.extend(struct.pack('<II', offset, refs[name] << 8 | 2))  # R_MIPS_32
    rel_name = len(names)
    if rel:
        names += b'.rel.data\0'
    payloads = [bytes(), payload, symbols, strings, names]
    if rel:
        payloads.append(rel)
    offsets, data = [0], bytearray(bytes(52))
    for part in payloads[1:]:
        while len(data) % 4:
            data.append(0)
        offsets.append(len(data))
        data.extend(part)
    while len(data) % 4:
        data.append(0)
    shoff = len(data)
    sections = [bytes(40),
                struct.pack('<10I', 1, 1, 3, 0, offsets[1], len(payload), 0, 0, 4, 0),
                struct.pack('<10I', 7, 2, 0, 0, offsets[2], len(symbols), 3, 2, 4, 16),
                struct.pack('<10I', 15, 3, 0, 0, offsets[3], len(strings), 0, 0, 1, 0),
                struct.pack('<10I', 23, 3, 0, 0, offsets[4], len(names), 0, 0, 1, 0)]
    if rel:
        sections.append(struct.pack('<10I', rel_name, 9, 0x40, 0, offsets[5], len(rel), 2, 1, 4, 8))
    data.extend(b''.join(sections))
    ident = b'\x7fELF\x01\x01\x01' + bytes(9)
    data[:52] = ident + struct.pack('<HHIIIIIHHHHHH', 1, 8, 1, 0, 0, shoff,
                                    0x1001, 52, 0, 0, 40, len(sections), 4)
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_bytes(data)
