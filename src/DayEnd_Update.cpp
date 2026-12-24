extern "C" {
#include "game/layout.h"
#include "game/day_end.h"
}

extern "C" {
typedef struct M M;
typedef struct DayEnd DayEnd;

struct M {
    int x;
};

extern void DayEnd_CallState(M *, DayEnd *);
extern int DayEnd_IsState(M *, const char *);
extern char D_089BBBC0[1], D_089BBBC8[1], D_089BBBD0[1];
extern void Layout_Update(Layout *);
extern void DayEnd_Detach(void);

extern void DayEnd_Update(DayEnd *dayEnd)
{
    M *m = ((M *)&dayEnd->state);
    DayEnd_CallState(m, dayEnd);
    if (DayEnd_IsState(m, D_089BBBC0) || DayEnd_IsState(m, D_089BBBC8) || DayEnd_IsState(m, D_089BBBD0))
        Layout_Update(&dayEnd->layout);
    if (dayEnd->finished == 1)
        DayEnd_Detach();
}
}
