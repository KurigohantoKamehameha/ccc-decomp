typedef struct Strm { int sema; char pad4[0x1C - 4]; int queued; char pad20[0x3C - 0x20]; int thread; } Strm;
typedef struct Arg { Strm *s; } Arg;
extern int D_08ADFD80;
extern int D_08ADFD84;
extern void func_08916EC8(int);
extern void func_089967BC(int);
extern int func_08917550(Strm *);
extern int func_08917548(Strm *);
extern int func_0891761C(Strm *);
extern int sceKernelDelayThread(unsigned int);
extern void func_089175FC(Strm *);
extern int func_08916C00(Arg *);
extern void func_089175E8(Strm *, int);
extern int func_089175F4(Strm *);
extern void func_089177D8(Strm *);
extern int sceKernelWaitSema(int, int, void *);
extern int sceKernelSignalSema(int, int);
extern void func_08916F8C(int);
extern void func_088E2CD4(void);
extern void func_08916E30(int, int);
extern int sceKernelExitThread(int);
int func_08917664(unsigned int argc, Arg **argv)
{
    Arg *a = *argv;
    Strm *s = a->s;
    func_08916EC8(s->thread);
    func_089967BC(1);
    for (;;) {
        if (func_08917550(s) && !func_08917548(s))
            break;
        if (func_0891761C(s) == 1) {
            sceKernelDelayThread(1000000);
            func_089175FC(s);
        }
        func_089175E8(s, func_08916C00(a));
        if (func_08917548(s) > 0) {
            if (func_089175F4(s) != 4) {
                func_089177D8(s);
                sceKernelWaitSema(s->sema, 1, 0);
                s->queued--;
                sceKernelSignalSema(s->sema, 1);
                D_08ADFD80++;
            }
        } else {
            D_08ADFD84++;
        }
        func_08916F8C(s->thread);
    }
    func_08916F8C(s->thread);
    func_088E2CD4();
    func_08916E30(s->thread, 0x40);
    sceKernelExitThread(0);
    return 0;
}
