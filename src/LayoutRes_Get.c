typedef struct Res { int id; int count; int *used; char *base; int f10; int f14; } Res;
extern Res g_LayoutRes[0x100];
void *LayoutRes_Get(int id, int mode)
{
    int i;
    Res *r;
    i = 0;
    r = g_LayoutRes;
    do {
        if (r->id == id && r->base != 0)
            break;
        i++;
        r++;
    } while (i < 0x100);
    if (i == 0x100)
        return 0;
    if (mode == 1)
        return r->base;
    {
        int j = 0;
        if (j < r->count) {
            int *u = r->used;
            do {
                if (*u == 0) {
                    *u = 1;
                    return r->base + j * 0xE0;
                }
                j++;
                u++;
            } while (j < r->count);
        }
    }
    return 0;
}
