int func_08979FAC(unsigned, unsigned);
int func_08979FE0(void);
int func_0897A530(void);
int func_0897A4E0(int before, int after)
{
    if (func_08979FAC(before, after) == 1)
        return 1;
    if (func_08979FE0() == 1)
        return 1;
    return func_0897A530() == 1;
}
