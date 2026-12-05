typedef struct {
    char task[0x10], layout[0x60], extra[0x60];
    float x, y;
    char padD8[8];
    int values[6];
    int fF8, fFC, f100, f104, f108, f10C;
    float f110;
    int f114, f118, f11C;
    unsigned char f120, f121;
} State;
extern void func_08805588(State *);
extern void Layout_Init(void *);
extern void func_0888CD5C(void *);
extern void func_0880562C(State *, int, int);
extern int D_08A287A0, D_08A287A4;
extern void func_08874024(State *, int), func_0887402C(State *, int);
State *func_08873CE8(State *self, int mode, int arg)
{
    int i;
    State *p;
    func_08805588(self);
    Layout_Init(self->layout);
    func_0888CD5C(self->extra);
    self->x = 0;
    self->y = 0;
    self->fF8 = 0;
    self->fFC = -1;
    self->f100 = 0;
    self->f104 = -1;
    self->f108 = 3;
    self->f10C = -1;
    self->f110 = 0;
    self->f114 = 1;
    self->f118 = -1;
    self->f11C = -1;
    self->f120 = 0;
    self->f121 = 0;
    i = 0;
    p = self;
    do {
        p->values[0] = 0;
        ++i;
        p = (State *)((char *)p + 4);
    } while (i < 6);
    func_0880562C(self, D_08A287A0, D_08A287A4);
    func_08874024(self, arg);
    func_0887402C(self, mode);
    return self;
}
