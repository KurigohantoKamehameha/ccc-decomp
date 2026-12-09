struct H { int f0; int f4; };
struct S { char p[0xC]; int fC; char q[0x44 - 0x10]; struct H *f44; char r[0x80 - 0x48]; int f80; char s[0xE0 - 0x84]; };
extern struct S D_08B65670[1];
void Script_PrepareSub(struct S *, int); void Script_Update(struct S *, void *); void func_0893A9B0(struct S *); void Script_LoadFile(struct S *, void *);
void func_088DD8A4(void *f, int i){ struct S *s = &D_08B65670[i]; if (!f) { if (!s->f80) return; Script_PrepareSub(s, s->f44->f4); Script_Update(s, 0); func_0893A9B0(s); } else { Script_LoadFile(s, f); s->fC = 0; Script_PrepareSub(s, s->f44->f0); Script_Update(s, 0); } }
