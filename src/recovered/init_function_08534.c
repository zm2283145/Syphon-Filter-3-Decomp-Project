/* SF3 retail BIN/INIT.OVL +0x8534 (runtime 0x80166EAC). Offset placeholder
 * name; no SF1/SF2 name is attested. Sets gobj byte +1 from the record
 * table's low 6 bits, or from model data +0xE4 for the two player gobjs, then
 * ORs in 0x40 when the inlined predicate holds. Rebuilt from SF3 retail. */
typedef struct Rec { char pad0[0x24]; unsigned short lo6:6; unsigned short b6:8; unsigned short b14:1; unsigned short b15:1; char pad26[4]; unsigned char kind; char pad2b[0x21]; } Rec;
typedef struct Gobj { char pad0; unsigned char f1; short id; char pad4[0x1C]; char *p20; } Gobj;
extern Gobj *D_8012D79C;
extern Gobj *D_8012DD30;
extern Rec *D_80121BFC;
static inline unsigned char is_special(Gobj *g) {
    int r = 0;
    if (g == D_8012D79C || g == D_8012DD30 || (D_80121BFC[g->id].kind != 0x41 && D_80121BFC[g->id].b14))
        r = 1;
    return r;
}
void InitFunction_08534(Gobj *g) {
    if (g == D_8012D79C || g == D_8012DD30)
        g->f1 = *(int *)(g->p20 + 0xE4);
    else
        g->f1 = D_80121BFC[g->id].lo6;
    if (is_special(g))
        g->f1 |= 0x40;
}


