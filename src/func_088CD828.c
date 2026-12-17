typedef struct O { char p0[0x50]; char a[0x60]; char b[1]; } O;
extern unsigned int D_08A29338;
void Se_Play(int);
void Layout_ClearFlags(void *, unsigned int);
void Layout_SetFlags(void *, unsigned int);
void Layout_PlayMotion(void *, int, unsigned char, unsigned char);
void func_088B6BD0(void *, int, unsigned char, unsigned char);
void func_088B8F00(void *);
void func_088CD828(O *o, int id, unsigned char rev, unsigned char loop)
{
    int on = 0;
    switch (id) {
    case 7:
    case 9:
        Se_Play(0x21A);
    case 8:
        on = 1;
        break;
    }
    if (on) {
        Layout_ClearFlags(o->b, D_08A29338);
        if (rev) func_088B6BD0(o->b, id, 1, loop);
        else Layout_PlayMotion(o->b, id, 1, loop);
        func_088B8F00(o->b);
    } else {
        Layout_SetFlags(o->b, D_08A29338);
        if (rev) func_088B6BD0(o->a, id, 1, loop);
        else Layout_PlayMotion(o->a, id, 1, loop);
    }
}
