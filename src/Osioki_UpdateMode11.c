#include "game/layout.h"

typedef struct {int a,b;unsigned char c,d;} Request;
typedef struct {
    char pad[0x1D0]; Layout layout; char pad230[0xCC]; char seq[0x10];
    int mode,a,b; unsigned char other,flag;
} State;
extern int Layout_IsMotionStop(Layout *),MenuInput_IsCirclePressed(int);
extern void Osioki_SetParam(void *,Request *),Osioki_SetPhase(void *,int);
void Osioki_UpdateMode11(State *s)
{
    switch (s->mode) {
    case 0:
        if (Layout_IsMotionStop(&s->layout)) {
            Request r;
            r.a = s->a;
            r.d = s->flag;
            r.c = 1;
            r.b = 10;
            void *seq = s->seq;
            Osioki_SetParam(seq, &r);
            Osioki_SetPhase(seq, 1);
        }
        break;
    case 1:
        if (MenuInput_IsCirclePressed(-1)) {
            Request r;
            r.a = s->a;
            r.b = s->b;
            r.d = s->flag;
            Request *rPtr = &r;
            void *seq = 0;
            r.c = 1;
            seq = s->seq;
            Osioki_SetParam(seq, rPtr);
            Osioki_SetPhase(seq, 3);
        }
        break;
    }
}
