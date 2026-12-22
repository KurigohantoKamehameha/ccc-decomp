struct Actor { char p[0x1C]; int f1C; char q[0x1B6C]; void *f1B8C, *f1B90; char r[0x4E]; unsigned char f1BE2; };
struct Save { char p[0xCC6]; short fCC6; };
extern "C" {
extern Save g_Save;
int Chara_GetKind(Actor *);
void *func_088E1A24(unsigned int, int);
void *Mem_New(unsigned int);
void Mem_Free(void *);
void func_08826A40(void *);
void func_08823C58(void *, void *);
void ServantParam_Copy(void *, void *, int);
void func_08823D18(void *, void *, int);
}
inline void *operator new(unsigned int n, int h) { return func_088E1A24(n, h); }
inline void *operator new(unsigned int n) { return Mem_New(n); }
struct Param { char p[0x6C]; Param() { func_08826A40(this); } };
inline void Set0(Actor *s, int id, void *data, int own) {
if (data && !own) s->f1B8C = data;
else {
if (!own || !data) {
if (s->f1BE2) s->f1B8C = func_088E1A24(0x16, 1); else s->f1B8C = Mem_New(0x16);
s->f1C |= 0x40000; data = s->f1B8C;
} else s->f1B8C = data;
func_08823C58(data, s->f1B90);
}
}
inline void Set1(Actor *s, int id, void *data, int own) {
if (data && !own) s->f1B8C = data;
else {
if (!own || !data) {
if (s->f1BE2) s->f1B8C = new(1) Param; else s->f1B8C = new Param;
s->f1C |= 0x40000;
} else s->f1B8C = data;
ServantParam_Copy(s->f1B8C, s->f1B90, g_Save.fCC6);
}
}
inline void Set2(Actor *s, int id, void *data, int own) {
if (data && !own) s->f1B8C = data;
else {
if (!own || !data) {
if (s->f1B8C) { Mem_Free(s->f1B8C); s->f1B8C = 0; }
if (s->f1BE2) s->f1B8C = func_088E1A24(0x58, 1); else s->f1B8C = Mem_New(0x58);
s->f1C |= 0x40000;
} else s->f1B8C = data;
func_08823D18(s->f1B8C, s->f1B90, id);
}
}
extern "C" void func_08829348(Actor *s, int id, void *data, bool own)
{
    switch (Chara_GetKind(s)) {
case 0: Set0(s, id, data, own); break;
case 1: Set1(s, id, data, own); break;
case 2: Set2(s, id, data, own); break;
default: s->f1B8C = 0; break;
}
}
