extern "C" {
extern char D_089BE6EC[];
int sprintf(char *, const char *, ...);
int Binder_LoadFile(int, char *, long long, unsigned long long, int, unsigned long long);
void func_0897C300(int, int *);
void func_0897C370(int, long long *);
void func_0896E640(void);
int sceKernelDelayThread(int);

int File_ReadAsync(int fd, const char *name, int c, int d, unsigned int e, int wait)
{
    char buf[256];
    long long r;
    int st;
    sprintf(buf, D_089BE6EC, name);
    if (Binder_LoadFile(fd, buf, d, e, c, e))
        return -1;
    if (!wait)
        return 1;
    for (;;) {
        func_0897C300(fd, &st);
        if (st == 2)
            break;
        func_0896E640();
        sceKernelDelayThread(10000);
    }
    func_0897C370(fd, &r);
    return (int)r;
}
}
