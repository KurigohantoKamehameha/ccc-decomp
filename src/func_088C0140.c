extern char D_089BBC48[1], D_089BBBD0[1];
void func_088B67B0(void *, int, int, int, int, int);
void func_088B6F70(void *, const char *, int);
void Layout_PlayMotion(void *, int, int, int);
int Se_Play(int);
int func_088B6C88(void *);
int func_088BBBB0(int);
void func_089A43BC(void *, int);
void func_089A437C(void *, const char *, int);
typedef struct O { char p[0x50]; char lay[0x60]; char fB0[0x10]; int state; char pC4[4]; int se; } O;
void func_088C0140(O *o)
{
    switch (o->state) {
    case 0:
        func_088B67B0(o->lay, 0x43D, 0x43D, 0x271, 1, 1);
        func_088B6F70(o->lay, D_089BBC48, 0x134000C);
        Layout_PlayMotion(o->lay, 0, 1, 0);
        o->se = Se_Play(0x1BE);
        func_089A43BC(o->fB0, 1);
        break;
    case 1:
        if (func_088B6C88(o->lay) == 1 && !func_088BBBB0(o->se))
            func_089A437C(o->fB0, D_089BBBD0, 0);
        break;
    }
}
