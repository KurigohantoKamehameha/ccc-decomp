extern int func_0882970C(int, int, int);
int func_088286D4(int a, int n, int b)
{
    int found[4] = { -1, -1, -1, -1 };
    int seen = 0, i;
    for (i = 0; i < 4; i++) {
        found[i] = func_0882970C(a, i, b);
        if (found[i] != -1) {
            if (n == seen)
                return found[i];
            seen++;
        }
    }
    return -1;
}
