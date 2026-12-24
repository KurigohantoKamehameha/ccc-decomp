extern int D_08AF2538;
extern const char D_08A243B4[], D_08A243E4[];
extern int func_089848EC(int, const char *);
extern int func_08984A78(int, const char *, int);
extern int func_0897F1DC(int, void *, int);
extern void criFsStdio_Finalize(void);

int criFsStdio_Initialize(int count, void *work, int size)
{
    int error;
    if (count < 0 || work == 0) {
        func_08984A78(0, D_08A243E4, -2);
        return -2;
    }
    if (D_08AF2538 != 0) {
        func_089848EC(0, D_08A243B4);
        return -1;
    }
    D_08AF2538 = 1;
    error = func_0897F1DC(count, work, size);
    if (error != 0) {
        criFsStdio_Finalize();
        return error;
    }
    return 0;
}
