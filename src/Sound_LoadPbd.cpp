#include "game/stl.h"
struct P { int f0, f4; void *f8, *fC; int f10; int Id() const { return f10; } };
struct Snd { List<P *> l; };
extern "C" { void *Sound_LoadFile(Snd *, char *); int SeVoice_BindBank(P *, void *, void *); void File_Free(void *); char *strcpy(char *, const char *); char *strcat(char *, const char *); extern char D_08A1BF94[1], D_08A1BF9C[1]; }

extern "C" int Sound_LoadPbd(Snd *s, const char *n){ char a[256], b[256]; strcpy(a, n); strcat(a, D_08A1BF94); strcpy(b, n); strcat(b, D_08A1BF9C);
 P *p = (P *)Mem_New(0x14); p->f8 = Sound_LoadFile(s, a); p->fC = Sound_LoadFile(s, b); p->f10 = SeVoice_BindBank(p, p->f8, p->fC);
 int bad = 0; if (p->f10 < 0) bad = 1; if (bad) { if (p->f8) File_Free(p->f8); if (p->fC) File_Free(p->fC); if (p) Mem_Free(p); return -1; } s->l.push_back(p); return p->Id(); }
