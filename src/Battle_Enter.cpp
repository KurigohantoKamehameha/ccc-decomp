struct Sc { char p[0x44]; int *f44; char q[0xE0 - 0x48]; Sc(); };
struct Hud { char d[0xAF0]; Hud(); };
struct X18 { char d[0x18]; X18(); };
struct Sub { int a, b, c; };
struct B { char p[0xE0]; Sc *fE0; char q[0x360 - 0xE4]; void *f360; char r[0x3E0 - 0x364]; Hud *f3E0; Sub sub[2]; char s[0x404 - 0x3FC]; int f404; };
extern "C" void *Mem_New(int);
inline void *operator new(unsigned n) { return Mem_New(n); }
extern "C" char D_089B13F4[1], D_089B140C[1];
extern "C" void *File_Load(char *, int, int, int, int, void *); extern "C" void Script_LoadFile(Sc *, char *); extern "C" void Script_PrepareSub(Sc *, int); extern "C" void Script_Update(Sc *, int);
extern "C" void Battle_Enter(B *b){ b->f360 = File_Load(D_089B13F4, 0, 0, -1, 0, 0); b->fE0 = new Sc; Script_LoadFile(b->fE0, D_089B140C); Script_PrepareSub(b->fE0, b->fE0->f44[0]); Script_Update(b->fE0, 1); b->f3E0 = new Hud; for (int i = 0; i < 2; i++) { b->sub[i].a = 0; b->sub[i].c = -1; b->sub[i].b = -1; } new X18; b->f404 = -1; }
