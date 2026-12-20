struct Arr1 {
    int count;
    struct E1 { int f0; } **data;
};
struct Arr2 {
    int count;
    struct E2 { int f0; void *f4; } **data;
};
extern struct Arr1 D_08B6CE38;
extern struct Arr2 D_08B6CE30;
extern void *g_Sound;
extern void *D_08A2B610;
extern unsigned char D_08A2B614;
void Sound_FreeBank(void *, int);
void Mem_Free(void *);
void Mem_FreeHeap3(void *);
void func_0895668C(void *);
void File_Free(void *);
void func_08966394(void) {
    if (D_08B6CE38.count > 0 && D_08B6CE38.data) {
        int i;
        for (i = 0; i < D_08B6CE38.count; i++) {
            if (D_08B6CE38.data[i]) {
                if (D_08B6CE38.data[i]->f0 >= 0) {
                    Sound_FreeBank(g_Sound, D_08B6CE38.data[i]->f0);
                }
                if (D_08B6CE38.data[i]) {
                    Mem_Free(D_08B6CE38.data[i]);
                    D_08B6CE38.data[i] = 0;
                }
                D_08B6CE38.data[i] = 0;
            }
        }
        if (D_08B6CE38.data) {
            Mem_FreeHeap3(D_08B6CE38.data);
            D_08B6CE38.data = 0;
        }
        D_08B6CE38.data = 0;
    }
    if (D_08B6CE30.count > 0 && D_08B6CE30.data) {
        int i;
        for (i = 0; i < D_08B6CE30.count; i++) {
            if (D_08B6CE30.data[i]) {
                if (D_08B6CE30.data[i]->f4) {
                    func_0895668C(D_08B6CE30.data[i]->f4);
                    File_Free(D_08B6CE30.data[i]->f4);
                    D_08B6CE30.data[i]->f4 = 0;
                }
                if (D_08B6CE30.data[i]) {
                    Mem_Free(D_08B6CE30.data[i]);
                    D_08B6CE30.data[i] = 0;
                }
                D_08B6CE30.data[i] = 0;
            }
        }
        if (D_08B6CE30.data) {
            Mem_FreeHeap3(D_08B6CE30.data);
            D_08B6CE30.data = 0;
        }
        D_08B6CE30.data = 0;
    }
    if (D_08A2B610) {
        File_Free(D_08A2B610);
        D_08A2B610 = 0;
    }
    D_08A2B614 = 0;
}
