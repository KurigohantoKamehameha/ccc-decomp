void *List_Init(void *, int);
void List_PushBack(void *, void *);
void func_0890F160(void *, int);
extern void *D_08A29A48;
extern char D_08A2CEC0[1];
typedef struct O { char pad[0x44]; void *vt; char p48[8]; float f50, f54, f58, f5C, f60, f64, f68, f6C, f70; unsigned char f74; } O;
O *func_088CD314(O *o)
{
    List_Init(o, 0);
    o->vt = D_08A2CEC0;
    o->f50 = 1.5f;
    o->f54 = 1.5f;
    o->f58 = 1.5f;
    o->f5C = 1.0f;
    o->f60 = 350.0f;
    o->f64 = 10.0f;
    o->f68 = 0.0f;
    o->f6C = 1.0f;
    o->f70 = 0.0f;
    o->f74 = 0;
    List_PushBack(D_08A29A48, o);
    func_0890F160(o, 5);
    return o;
}
