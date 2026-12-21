typedef struct { char p[0x10]; unsigned int state; } SM;
typedef struct { char p[0x70]; int color; char q[0x2C]; SM sm; unsigned char busy; int alpha, time; } S;
extern int D_089B4CD8;
extern void func_089A049C(SM *, int);
extern void func_089A045C(SM *, void *, int);
extern int func_088BB204(int);
extern void func_0887334C(S *);
void func_088737D8(S *s)
{
    unsigned char *busy;
    switch (s->sm.state) {
    case 0:
        func_089A049C(&s->sm, 1);
        s->alpha = 0;
        break;
    case 1:
        s->alpha += 0xFF / s->time;
        s->alpha++;
        if (s->alpha >= 0xFF) {
            s->alpha = 0xFF;
            func_089A049C(&s->sm, 2);
        }
        break;
    case 2:
        if (func_088BB204(-1))
            func_0887334C(s);
        busy = &s->busy;
        if (!*busy)
            func_089A049C(&s->sm, 3);
        break;
    case 3:
        s->alpha -= 0xFF / s->time;
        if (s->alpha <= 0) {
            s->alpha = 0;
            func_089A049C(&s->sm, 4);
        }
        break;
    case 4:
        func_089A045C(&s->sm, &D_089B4CD8, 0);
        break;
    }
    signed char a = s->alpha & 0xFF;
    s->color = (a & 0xFF) << 24 | (s->color >> 16 & 0xFF) << 16 | (s->color >> 8 & 0xFF) << 8 | (s->color & 0xFF);
}
