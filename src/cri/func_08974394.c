#include "game/ref.h"
#include "game/addr.h"

struct E { unsigned int id; int v; }; extern int D_08AF0F74; extern REF(struct E) D_08AF0F70;
struct E* func_08974394(UAddr id){ int lo, hi, mid; struct E* t = D_08AF0F70; struct E* e; hi = D_08AF0F74 - 1; lo = 0; if (id == 0) return 0; while (lo <= hi) { mid = (lo + hi) / 2; e = &t[mid]; if (e->id == id) return e; if (e->id < id) lo = mid + 1; else hi = mid - 1; } return 0; }
