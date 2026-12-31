#include "game/ref.h"

int strcmp(const char *a, const char *b);
struct Val { unsigned char type; char pad[7]; union { unsigned char uc; signed char sc; unsigned short us; short ss; int i; float f; double d; REF(char) s; int w[4]; } u; };
int func_08987704(struct Val *a, struct Val *b)
{
    int r;
    if (a->type != b->type) return 0;
    r = 1;
    switch (a->type) {
    case 0: if (a->u.uc != b->u.uc) return 0; break;
    case 1: if (a->u.sc != b->u.sc) return 0; break;
    case 2: if (a->u.us != b->u.us) return 0; break;
    case 3: if (a->u.ss != b->u.ss) return 0; break;
    case 4: case 5: if (a->u.i != b->u.i) return 0; break;
    case 6: case 7: if (a->u.w[0] == b->u.w[0] && a->u.w[1] == b->u.w[1]) break; return 0;
    case 8: if (a->u.f != b->u.f) return 0; break;
    case 9: if (a->u.d != b->u.d) return 0; break;
    case 10: if (a->u.s == 0 || b->u.s == 0) { if (a->u.s != b->u.s) return 0; break; } if (strcmp(a->u.s, b->u.s) != 0) return 0; break;
    case 11: if (a->u.w[0] != b->u.w[0]) return 0; if (a->u.w[1] != b->u.w[1]) return 0; break;
    case 12: if (a->u.w[0] != b->u.w[0] || a->u.w[1] != b->u.w[1] || a->u.w[2] != b->u.w[2] || a->u.w[3] != b->u.w[3]) return 0; break;
    default: r = 1; break;
    }
    return 1;
}
