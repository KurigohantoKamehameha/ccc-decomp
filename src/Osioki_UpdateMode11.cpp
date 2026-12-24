#include "game/layout.h"
#include "game/osioki.h"

extern "C" {
typedef struct Request
{
    int a, b;
    unsigned char c, d;
} Request;

extern int Layout_IsMotionStop(Layout *), MenuInput_IsCirclePressed(int);
extern void Osioki_SetParam(void *, Request *), Osioki_SetPhase(void *, int);

void Osioki_UpdateMode11(Osioki *osioki)
{
    switch (osioki->state.phase) {
    case 0:
        if (Layout_IsMotionStop(&osioki->charaLayout)) {
            Request r;
            r.a = osioki->params.cursor;
            r.d = osioki->params.f9;
            r.c = 1;
            r.b = 10;
            void *seq = ((char *)&osioki->state);
            Osioki_SetParam(seq, &r);
            Osioki_SetPhase(seq, 1);
        }
        break;
    case 1:
        if (MenuInput_IsCirclePressed(-1)) {
            Request r;
            r.a = osioki->params.cursor;
            r.b = osioki->params.cursorState;
            r.d = osioki->params.f9;
            Request *rPtr = &r;
            void *seq = 0;
            r.c = 1;
            seq = ((char *)&osioki->state);
            Osioki_SetParam(seq, rPtr);
            Osioki_SetPhase(seq, 3);
        }
        break;
    }
}
}
