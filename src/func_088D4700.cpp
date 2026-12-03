extern "C" {
extern char D_08A2CF20[1], D_08A2CF58[1], D_08A2D498[1], D_08A2CF70[1], D_08A2CFA8[1];
typedef struct Iface { void *vt; } Iface;
inline void Iface_Dtor(Iface *i) { if (i) i->vt = D_08A2D498; }
extern int D_08A29620;
extern void func_088D4A54(void *);
extern void func_088D9D70(void);
extern void func_088BA88C(void *, int);
extern void Layout_Delete(void *, int);
extern void List_Release(void *, int);
extern void Mem_Free(void *);

typedef struct S { char p0[0x44]; void *vt; Iface i; int pad4C; char m50[0xB0 - 0x50]; char mB0[0x110 - 0xB0]; char m110[4]; } S;
void func_088D4700(S *s, unsigned int flags)
{
    if (s) {
        s->vt = D_08A2CF20;
        s->i.vt = D_08A2CF58;
        func_088D4A54(s);
        D_08A29620 = 0;
        func_088D9D70();
        func_088BA88C(s->m110, 2);
        Layout_Delete(s->mB0, 2);
        Layout_Delete(s->m50, 2);
        Iface_Dtor(&s->i);
        List_Release(s, 0);
        if (flags & 1) Mem_Free(s);
    }
}

}
