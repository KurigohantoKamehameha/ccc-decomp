struct V { char p[0x10]; int f10; };
extern "C" V *func_088B8A24(void *, int);
extern "C" void func_088B9D74(void *, int, int);
extern "C" bool func_088B6DB4(void *o, int id, unsigned char flag)
{
    V *v = func_088B8A24(o, id);
    if (!v) return false;
    if (flag == 1) func_088B9D74(o, id, v->f10);
    else func_088B9D74(o, id, -1);
    return true;
}
