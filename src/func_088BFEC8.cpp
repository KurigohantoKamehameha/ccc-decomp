extern "C" {
#include "game/layout.h"
}

extern "C" {
typedef struct M M;
typedef struct S S;
struct M { int x; };
struct S {
    char pad[0x50];
    Layout layout;
    M mB0;
    char pB4[0xCC - 0xB4];
    unsigned char bCC;
};
extern void func_089A4294(M *, S *);
extern int func_089A4400(M *, const char *);
extern char D_089BBBC0[1], D_089BBBC8[1], D_089BBBD0[1];
extern void Layout_Update(Layout *);
extern void func_088BFE98(void);

extern void func_088BFEC8(S *s)
{
    M *m = &s->mB0;
    func_089A4294(m, s);
    if (func_089A4400(m, D_089BBBC0) || func_089A4400(m, D_089BBBC8) || func_089A4400(m, D_089BBBD0)) Layout_Update(&s->layout);
    if (s->bCC == 1) func_088BFE98();
}

}
