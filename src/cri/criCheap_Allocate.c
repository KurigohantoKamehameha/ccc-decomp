#include "game/ref.h"
#include "game/addr.h"

extern char D_08A24BFC[1]; void func_089848EC(int, const char*); struct N { REF(struct N) f0; REF(struct N) f4; REF(char) f8; int fC; REF(char) f10; };
char* criCheap_Allocate(struct N* h, int size, unsigned align){ struct N* last; char* start; struct N* p; char* n; if (h == 0) { func_089848EC(0, D_08A24BFC); return 0; } last = h; while (last->f4 != 0) last = last->f4; start = (char*)(((UAddr)last->f8 + align - 1) / align * align); p = (struct N*)(((UAddr)(start + size) + 7) & ~7); n = (char*)p + 0x14; if (h->f10 < n) return 0; last->f8 = start; p->f8 = n; last->f4 = p; p->f0 = last; p->f4 = 0; p->f10 = h->f10; return last->f8; }
