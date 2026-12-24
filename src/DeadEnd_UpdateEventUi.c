typedef struct { char p[0x10]; unsigned int state; } SM;
typedef struct { char p[0x70]; int color; char q[0x2C]; SM sm; unsigned char busy; int alpha, time; } S;
extern int DeadEnd_Unload_method;
extern void DeadEnd_SetPhase(SM *, int);
extern void DeadEnd_SetState(SM *, void *, int);
extern int MenuInput_IsCirclePressed(int);
extern void DeadEnd_StartClose(S *);
extern void EventUI_Open(int, int);
extern void *EventUI_Get(void);
extern void EventUI_SetMotion(void *, int, unsigned char);
extern int EventUI_IsReady(void);
extern void EventUI_Close(void);
void DeadEnd_UpdateEventUi(S *s)
{
    unsigned char *busy;
    void *o;
    switch (s->sm.state) {
    case 0:
        EventUI_Open(0, 0);
        o = EventUI_Get();
        if (o)
            EventUI_SetMotion(o, 4, 0);
        DeadEnd_SetPhase(&s->sm, 1);
        s->alpha = 0;
        break;
    case 1:
        if (EventUI_Get()) {
            if (EventUI_IsReady())
                DeadEnd_SetPhase(&s->sm, 2);
        } else {
            DeadEnd_SetPhase(&s->sm, 2);
        }
        break;
    case 2:
        s->alpha += 0xFF / s->time;
        s->alpha++;
        if (s->alpha >= 0xFF) {
            s->alpha = 0xFF;
            DeadEnd_SetPhase(&s->sm, 3);
        }
        break;
    case 3:
        if (MenuInput_IsCirclePressed(-1))
            DeadEnd_StartClose(s);
        busy = &s->busy;
        if (!*busy)
            DeadEnd_SetPhase(&s->sm, 4);
        break;
    case 4:
        s->alpha -= 0xFF / s->time;
        if (s->alpha <= 0) {
            s->alpha = 0;
            DeadEnd_SetPhase(&s->sm, 5);
        }
        break;
    case 5:
        EventUI_Close();
        DeadEnd_SetState(&s->sm, &DeadEnd_Unload_method, 0);
        break;
    }
    signed char a = s->alpha & 0xFF;
    s->color = (a & 0xFF) << 24 | (s->color >> 16 & 0xFF) << 16 | (s->color >> 8 & 0xFF) << 8 | (s->color & 0xFF);
}
