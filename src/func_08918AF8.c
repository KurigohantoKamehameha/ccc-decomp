typedef struct Mutex { int id; int f4; } Mutex;
extern char D_08A1D400[1];
void memset(void *p, int c, int n);
int sceKernelCreateMutex(const char *name, int attr, int count, void *opt);
int func_08918AF8(Mutex *m)
{
    int r = 0;
    memset(m, 0, 8);
    m->id = sceKernelCreateMutex(D_08A1D400, 0, 0, 0);
    if (m->id < 0)
        r = m->id;
    return r;
}
