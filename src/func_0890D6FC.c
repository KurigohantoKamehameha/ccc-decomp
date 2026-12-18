extern char D_089BE6EC[];
int sprintf(char *, const char *, ...);
int func_0890B3C0(int, char *, long long, unsigned long long, int, unsigned long long);
void func_0897C300(int, int *);
void func_0897C370(int, long long *);
void func_0896E640(void);
int sceKernelDelayThread(int);
int func_0890D6FC(int fd, const char *name, int c, int d, unsigned int e, int wait) {
    char buf[256];
    long long r; int st;
    sprintf(buf, D_089BE6EC, name);
    if (func_0890B3C0(fd, buf, d, e, c, e)) return -1;
    if (!wait) return 1;
    for (;;) { func_0897C300(fd, &st); if (st == 2) break; func_0896E640(); sceKernelDelayThread(10000); }
    func_0897C370(fd, &r);
    return (int)r;
}
