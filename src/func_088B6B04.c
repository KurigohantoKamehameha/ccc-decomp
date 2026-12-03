typedef struct L { void *res; char p4[0x3C]; float x, y; } L;
extern int D_08A29338;
extern int func_088B8838(L *, int);
extern void func_088B9D30(void *, float, float);
void func_088B6B04(L *l)
{
    if (func_088B8838(l, D_08A29338) != 1) func_088B9D30(l->res, l->x, l->y);
}
