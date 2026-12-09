int func_08953B00(int p0);
extern int D_08AF0CE0;

int func_089565E8(int p0, int p1, int p2) {
    if ((D_08AF0CE0 & 1) && (p0 != 0)) {
        if (func_08953B00(p0) != 0) {
            return 1;
        }
        return func_08953C60(p0, p1, p2);
    }
    return 0;
}
