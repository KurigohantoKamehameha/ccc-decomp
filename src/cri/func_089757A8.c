extern void func_08974F1C(int *, int *, int *, int *, int *);

int func_089757A8(int *header)
{
    int total = 0;
    int larger;
    int a = 0;
    int c = 0;
    int b = 0;
    int last;
    int sum;
    if (*header != 0x12)
        return -1;
    func_08974F1C(header, &total, &a, &b, &c);
    last = c;
    sum = a + last + b;
    larger = sum > total;
    return larger ? sum : total;
}
