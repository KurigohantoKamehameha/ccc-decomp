extern int func_088251EC(int, void *, void *);
extern int func_088270A0(void *);
extern void func_088272C4(void *, int);
int func_08825358(int id, void *actor, unsigned char apply)
{
    int cost, result;
    if (id < 0 || id >= 0x212)
        return 0;
    cost = func_088251EC(id, actor, 0);
    result = func_088270A0(actor) - cost >= 0;
    if (result && apply)
        func_088272C4(actor, -cost);
    return result;
}
