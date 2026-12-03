extern "C" {
extern char D_08A2CF20[1], D_08A2CF58[1], D_08A2D498[1], D_08A2CF70[1], D_08A2CFA8[1];
typedef struct Iface { void *vt; } Iface;
inline void Iface_Dtor(Iface *i) { if (i) i->vt = D_08A2D498; }
extern void Layout_Delete(void *, int);
extern void func_089A4AE4(void *, int);
extern void List_Release(void *, int);
extern void Mem_Free(void *);

typedef struct T { char p0[0x44]; void *vt; Iface i; int pad4C; char m50[0xB0 - 0x50]; char mB0[4]; } T;
void func_088D5428(T *s, unsigned int flags)
{
    if (s) {
        s->vt = D_08A2CF70;
        s->i.vt = D_08A2CFA8;
        func_089A4AE4(s->mB0, 2);
        Layout_Delete(s->m50, 2);
        Iface_Dtor(&s->i);
        List_Release(s, 0);
        if (flags & 1) Mem_Free(s);
    }
}

}
