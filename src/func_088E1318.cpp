/* 0x088E1318 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Resets the state field (+0x48) and calls func_0896C314(0). */
struct Obj { char pad[0x48]; int state; };
extern "C" void func_0896C314(int);

extern "C" void func_088E1318(Obj *p)
{
    p->state = 0;
    func_0896C314(0);
}
