extern const char D_08A24264[];
extern void func_08984930(int, const char *, unsigned, int);
extern void *func_0897E254(unsigned);
extern void func_0897E1B8(void *);

int func_0897E534(unsigned index)
{
    void *entry;
    if (index >= 8) {
        func_08984930(0, D_08A24264, index, 7);
        return -2;
    }
    entry = func_0897E254(index);
    if (!entry)
        return 0;
    func_0897E1B8(entry);
    return 0;
}
