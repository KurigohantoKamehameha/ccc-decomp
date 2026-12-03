extern int func_08833558(int);
extern void func_08833614(int *, int);

void func_088336E8(int *st, int x)
{
    int s = *st;
    if (s == 0) func_08833614(st, x);
    else if (s == 1) { if (!func_08833558(s)) func_08833614(st, x); }
    else if (s == 2) { if (!func_08833558(s)) func_08833614(st, x); }
    else if (s == 3) { if (!func_08833558(s)) func_08833614(st, x); }
}
