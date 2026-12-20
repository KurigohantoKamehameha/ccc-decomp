struct PartFlag {
    int part;
    int flag;
};
struct Status {
    char pad0[0x50];
    char layout[0x60];
    char fB0[0x2B0];
    char f360[0x7B0];
    char fB10[0x410];
    char fF20[0x6C];
    char task[0x10];
    int state;
    unsigned char ready;
    char padFA1[3];
    int fFA4;
    int fFA8;
    int fFAC;
};
extern "C" PartFlag D_089BAF1C[18];
extern "C" const char *D_08A290F0[24];
extern "C" char D_089BACC8[1];
extern "C" void Layout_Setup(void *, int, int, int, int, int);
extern "C" void Layout_SetPartNamed(void *, int, int);
extern "C" void Layout_ShowPartNamed(void *, const char *, int);
extern "C" void Layout_PlayMotion(void *, int, int, int);
extern "C" int Layout_IsMotionEnd(void *);
extern "C" void func_089A40F0(void *, int);
extern "C" void func_089A40B0(void *, void *, int);
extern "C" void func_088B0F68(void *);
extern "C" void func_088B12F4(void *);
extern "C" void func_088B176C(void *);
extern "C" void func_0888CDD4(void *);

extern "C" void func_088B08DC(Status *s)
{
    switch (s->state) {
    case 0:
        unsigned char *ready = &s->ready;
        if (*ready == 1) func_089A40F0(s->task, 1);
        break;
    case 1: {
        void *layout = s->layout;
        Layout_Setup(layout, 0x407, 0x407, 0x136, 1, 1);
        for (unsigned int i = 0; i < 18; i++) Layout_SetPartNamed(layout, D_089BAF1C[i].part, D_089BAF1C[i].flag);
        for (unsigned int i = 0; i < 24; i++) Layout_ShowPartNamed(layout, D_08A290F0[i], 0);
        func_088B0F68(s->fB0);
        func_088B12F4(s->f360);
        func_088B176C(s->fB10);
        func_0888CDD4(s->fF20);
        Layout_PlayMotion(layout, 4, 0, 0);
        func_089A40F0(s->task, 2);
        break;
    }
    case 2:
        if (Layout_IsMotionEnd(s->layout) == 1) {
            s->fFA4 = 0;
            s->fFA8 = 0;
            s->fFAC = 0;
            func_089A40B0(s->task, D_089BACC8, 0);
        }
        break;
    }
}
