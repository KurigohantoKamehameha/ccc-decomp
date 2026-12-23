typedef struct El { char p[0x50]; int f50; int f54; char q[0xE0 - 0x58]; } El;
typedef struct Res { int id; int count; int *used; El *base; int f10; int f14; } Res;
extern Res g_LayoutRes[0x100];
void LayoutRes_ReturnCopy(int id, void *p)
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
        return;
    {
        int j = 0;
        int n = r->count;
        for (; j < n; j++) {
            if (&r->base[j] == p) {
                r->used[j] = 0;
                r->base[j].f50 = 0;
                r->base[j].f54 = 0;
                break;
            }
        }
    }
}
