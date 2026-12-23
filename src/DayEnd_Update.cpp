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
extern void DayEnd_CallState(M *, S *);
extern int DayEnd_IsState(M *, const char *);
extern char D_089BBBC0[1], D_089BBBC8[1], D_089BBBD0[1];
extern void Layout_Update(Layout *);
extern void DayEnd_Detach(void);

extern void DayEnd_Update(S *s)
{
    M *m = &s->mB0;
    DayEnd_CallState(m, s);
    if (DayEnd_IsState(m, D_089BBBC0) || DayEnd_IsState(m, D_089BBBC8) || DayEnd_IsState(m, D_089BBBD0)) Layout_Update(&s->layout);
    if (s->bCC == 1) DayEnd_Detach();
}

}
