extern int func_089834B4(int);
extern int func_08974488(int);
extern int func_089834BC(void);

int func_08974D40(int base)
{
    int size = func_089834B4(0x800);
    size = func_08974488(size) + base;
    size = size + func_089834BC() * 28 + 28;
    return size;
}
