extern char D_089BD5D8[1];
void Layout_Setup(void *, int, int, int, int, int);
void Layout_PlayMotion(void *, int, int, int);
int Layout_IsMotionEnd(void *);
void func_088BBBCC(void *);
void func_088BBBD8(void);
typedef struct O { char p[0x48]; char f48[8]; char lay[0x60]; char fB0[0x10]; int state; } O;
void func_088D574C(O *);
void func_089A4C38(void *, int);
void func_089A4BF8(void *, const char *, int);
void func_088D55D0(O *o)
{
    switch (o->state) {
    case 0:
        Layout_Setup(o->lay, 0x410, 0x41A, 0x18F, 1, 1);
        Layout_PlayMotion(o->lay, 0, 1, 0);
        func_088BBBCC(o->f48);
        func_089A4C38(o->fB0, 1);
        break;
    case 1:
        func_088D574C(o);
        if (Layout_IsMotionEnd(o->lay) == 1)
            func_089A4C38(o->fB0, 2);
        break;
    case 2:
        func_088BBBD8();
        func_089A4BF8(o->fB0, D_089BD5D8, 0);
        break;
    }
}
