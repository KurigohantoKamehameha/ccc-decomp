extern void *LayoutRes_Get(int, int);
extern void func_088B988C(int);
extern void func_088E4AE0(void *, void *);
void *func_088B9964(int id, void *ptr, unsigned char reset, unsigned char load)
{
    void *res = LayoutRes_Get(id, load != 0);
    if (!res)
        return 0;
    if (reset == 1)
        func_088B988C(id);
    func_088E4AE0(res, ptr);
    return res;
}
