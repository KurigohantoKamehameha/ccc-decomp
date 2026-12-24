extern const char D_08A24318[], D_08A24324[];
extern int func_08984A78(int, const char *, int);
extern void *func_0897E6C8(void *, void *);
extern void *func_0897E888(void *, void *);

void *func_0897E9C8(void *binder, void *path, const char *mode)
{
    if (mode == 0) {
        func_08984A78(0, D_08A24324, -2);
        return 0;
    }
    if (path == 0) {
        func_08984A78(0, D_08A24318, -2);
        return 0;
    }
    if (*mode == 'r')
        return func_0897E6C8(binder, path);
    if (*mode == 'w')
        return func_0897E888(binder, path);
    return 0;
}
