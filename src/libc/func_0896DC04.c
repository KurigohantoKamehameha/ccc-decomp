extern char *D_08AF0CE8;
extern char *D_08AF0CEC;
extern char *D_08AF0CF0;
extern int D_08AF0CF4;
extern int D_08A29A28 __attribute__((weak));
extern const char D_08A2126C[];

int sceKernelAllocPartitionMemory(int, const char *, int, int, int);
void *sceKernelGetBlockHeadAddr(int);

void *func_0896DC04(int incr) {
    if (D_08AF0CEC == 0) {
        int size = 0x10000;
        if (&D_08A29A28 != 0) {
            if (D_08A29A28 == 0) {
                return (void *)-1;
            }
            size = D_08A29A28 << 10;
        }
        if (size != 0) {
            int id = sceKernelAllocPartitionMemory(2, D_08A2126C, 3, size, 0x1000);
            D_08AF0CF4 = id;
            if (id > 0) {
                char *p = (char *)sceKernelGetBlockHeadAddr(id);
                D_08AF0CF0 = p + size;
                D_08AF0CE8 = p;
                D_08AF0CEC = p;
            }
        }
    }
    if (D_08AF0CEC != 0) {
        char *old = D_08AF0CE8;
        char *p = old + incr;
        if (p >= D_08AF0CEC && p <= D_08AF0CF0) {
            D_08AF0CE8 = p;
            return old;
        }
    }
    return (void *)-1;
}
