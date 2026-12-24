#include "game/dead_end.h"

extern int DeadEnd_Unload_method;
extern void DeadEnd_SetPhase(StateProp *, int);
extern void DeadEnd_SetState(StateProp *, void *, int);
extern int MenuInput_IsCirclePressed(int);
extern void DeadEnd_StartClose(DeadEnd *);
extern void EventUI_Open(int, int);
extern void *EventUI_Get(void);
extern void EventUI_SetMotion(void *, int, unsigned char);
extern int EventUI_IsReady(void);
extern void EventUI_Close(void);
void DeadEnd_UpdateEventUi(DeadEnd *s)
{
    unsigned char *busy;
    void *o;
    switch (s->state.phase) {
    case 0:
        EventUI_Open(0, 0);
        o = EventUI_Get();
        if (o)
            EventUI_SetMotion(o, 4, 0);
        DeadEnd_SetPhase(&s->state, 1);
        s->alpha = 0;
        break;
    case 1:
        if (EventUI_Get()) {
            if (EventUI_IsReady())
                DeadEnd_SetPhase(&s->state, 2);
        } else {
            DeadEnd_SetPhase(&s->state, 2);
        }
        break;
    case 2:
        s->alpha += 0xFF / s->fadeFrames;
        s->alpha++;
        if (s->alpha >= 0xFF) {
            s->alpha = 0xFF;
            DeadEnd_SetPhase(&s->state, 3);
        }
        break;
    case 3:
        if (MenuInput_IsCirclePressed(-1))
            DeadEnd_StartClose(s);
        busy = &s->params.busy;
        if (!*busy)
            DeadEnd_SetPhase(&s->state, 4);
        break;
    case 4:
        s->alpha -= 0xFF / s->fadeFrames;
        if (s->alpha <= 0) {
            s->alpha = 0;
            DeadEnd_SetPhase(&s->state, 5);
        }
        break;
    case 5:
        EventUI_Close();
        DeadEnd_SetState(&s->state, &DeadEnd_Unload_method, 0);
        break;
    }
    signed char a = s->alpha & 0xFF;
    s->image.color = (a & 0xFF) << 24 | (s->image.color >> 16 & 0xFF) << 16 | (s->image.color >> 8 & 0xFF) << 8 | (s->image.color & 0xFF);
}
