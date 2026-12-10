void *List_Init(void *, int);
void List_PushBack(void *, void *);
void func_0890F160(void *, int);
extern void *D_08A29A48;
extern char D_08A2CFF0[1];
typedef struct { float x, y; int z, w; } V4;
void func_088B9400(V4 *);
typedef struct O { char pad[0x44]; void *vt; char p48[8]; V4 v50; char p60[0x10]; union { int f70; struct { int id; } k; }; int f74, f78; char p7C[0xC]; int f88; } O;
O *func_088E104C(O *o)
{
    V4 t;
    List_Init(o, 0);
    o->vt = D_08A2CFF0;
    func_088B9400(&o->v50);
    List_PushBack(D_08A29A48, o);
    func_0890F160(o, 7);
    t.x = 0.0f;
    t.y = 0.0f;
    o->v50 = t;
    o->k.id = -1;
    o->f70 = -1;
    o->f74 = 3;
    o->f78 = 13;
    o->f88 = 1;
    return o;
}
