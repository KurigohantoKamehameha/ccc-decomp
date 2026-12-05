extern int func_08829600(void *);
extern int func_08825CC4(unsigned char, int, int);
extern void func_08826DDC(void *, int);
int func_088261BC(void *source, void *target, int amount, unsigned char kind)
{
    int base = func_08829600(source);
    float value = ((float)((int)((unsigned int)base + (unsigned int)amount + 32u)) * 0.5f) * (float)amount;
    int scale = func_08825CC4(kind, 240, 271);
    int total = (int)((value * (float)scale) * (1.0f / 256.0f));
    if (total > 0)
        func_08826DDC(target, total);
    return total;
}
