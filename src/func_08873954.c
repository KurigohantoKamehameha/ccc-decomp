typedef struct { char p[0x10]; unsigned int state; } SM;
typedef struct { char p[0x70]; int color; char q[0x2C]; SM sm; unsigned char busy; int alpha, time; } S;
extern int D_089B4CD8;
extern void DeadEnd_SetPhase(SM *, int);
extern void DeadEnd_SetState(SM *, void *, int);
extern int MenuInput_IsCirclePressed(int);
extern void func_0887334C(S *);
extern void func_088785E0(int, int);
extern void *func_088786C0(void);
extern void func_08878774(void *, int, unsigned char);
extern int func_08878684(void);
extern void func_0887861C(void);
void func_08873954(S *s)
{
    unsigned char *busy;
    void *o;
    switch (s->sm.state) {
    case 0:
        func_088785E0(0, 0);
        o = func_088786C0();
        if (o)
            func_08878774(o, 4, 0);
        DeadEnd_SetPhase(&s->sm, 1);
        s->alpha = 0;
        break;
    case 1:
        if (func_088786C0()) {
            if (func_08878684())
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
            func_0887334C(s);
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
        func_0887861C();
        DeadEnd_SetState(&s->sm, &D_089B4CD8, 0);
        break;
    }
    signed char a = s->alpha & 0xFF;
    s->color = (a & 0xFF) << 24 | (s->color >> 16 & 0xFF) << 16 | (s->color >> 8 & 0xFF) << 8 | (s->color & 0xFF);
}
