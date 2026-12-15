typedef struct C { int sema; char p[0x10]; int n; char q[8]; int h; } C;
typedef struct X { int a; C *c; } X;
extern int D_08AEFDC0;
extern int D_08AEFDC4;
void func_08916E68(int);
void func_08916F8C(int);
int func_08918510(C *);
int func_08918508(C *);
void func_08918770(C *);
int sceKernelWaitSema(int, int, void *);
int sceKernelSignalSema(int, int);
int sceKernelDelayThread(unsigned int);
int func_0899A090(int);
void func_08916E30(int, int);
int sceKernelExitThread(int);
int func_08918554(unsigned int argc, X **argp)
{
    C *c = (*argp)->c;
    func_08916E68(c->h);
    func_08916F8C(c->h);
    for (;;) {
        if (func_08918510(c) && !func_08918508(c)) break;
        if (func_08918508(c) > 0) {
            func_08918770(c);
            sceKernelWaitSema(c->sema, 1, 0);
            c->n--;
            sceKernelSignalSema(c->sema, 1);
            D_08AEFDC0++;
        } else {
            D_08AEFDC4++;
            sceKernelDelayThread(1000);
        }
    }
    while (func_0899A090(0)) sceKernelDelayThread(1000);
    func_08916E30(c->h, 0x80);
    sceKernelExitThread(0);
    return 0;
}
