#include "game/layout.h"
#include "game/osioki.h"
#include "game/layout_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/osioki_funcs.h"

extern "C" {
typedef struct Request
{
    int a, b;
    unsigned char c, d;
} Request;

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
            Osioki_SetParam((OsiokiProperty *)seq, (const OsiokiValue *)&r);
            Osioki_SetPhase((ScreenState *)seq, 1);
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
            Osioki_SetParam((OsiokiProperty *)seq, (const OsiokiValue *)rPtr);
            Osioki_SetPhase((ScreenState *)seq, 3);
        }
        break;
    }
}
}
