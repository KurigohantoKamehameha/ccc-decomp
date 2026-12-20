extern char D_089B8354[1], D_089B7FC8[1];
void Layout_ShowPartNamed(void *, const char *, int);
void Layout_PlayMotion(void *, int, int, int);
int Layout_IsMotionEnd(void *);
void func_089A2380(void *, int);
void func_089A2314(void *, void *, int);
typedef struct O { char p[0x60]; char lay[0x248]; char f2A8[0x10]; int state; } O;
void func_0888F18C(O *o)
{
    switch (o->state) {
    case 0:
        Layout_ShowPartNamed(o->lay, D_089B8354, 0);
        Layout_PlayMotion(o->lay, 0, 0, 0);
        func_089A2380(o->f2A8, 1);
        break;
    case 1:
        if (Layout_IsMotionEnd(o->lay) == 1)
            func_089A2314(o->f2A8, D_089B7FC8, 0);
        break;
    }
}
