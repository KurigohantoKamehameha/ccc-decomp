extern const char D_08A24868[];
extern int func_08984A78(int, const char *, int);
extern int func_08984BB0(int, int);

int func_0898066C(int count, int size, int *out)
{
    int unit;
    int aligned;
    if (count < 0 || size < 0) {
        func_08984A78(0, D_08A24868, -2);
        return -2;
    }
    if (out != 0) {
        aligned = (size + 7) / 8 * 8;
        unit = aligned + 200;
        if (count == 0)
            *out = 0;
        else
            *out = func_08984BB0(unit, count);
    }
    return 0;
}
