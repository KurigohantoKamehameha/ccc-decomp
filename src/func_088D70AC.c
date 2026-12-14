typedef struct Slot { int bank; int tag; } Slot;
typedef struct O { char p[0x201C]; Slot slot[20]; char p2[0x2CD4 - 0x20BC]; int count; } O;
extern void *g_Sound;
int func_088D9AC4(int);
int Sound_LoadBank(void *, int);
void func_088D70AC(O *o, int id, int tag)
{
    int i;
    char *q;
    int b;
    if (o->count < 20) {
        i = 0;
        q = (char *)o;
        do {
            i++;
            if (((O *)q)->slot[0].bank < 0) {
                b = func_088D9AC4(id);
                if (b < 0) return;
                if (!Sound_LoadBank(g_Sound, b)) return;
                i = o->count;
                ((O *)q)->slot[0].bank = b;
                ((O *)q)->slot[0].tag = tag;
                o->count = i + 1;
                break;
            }
            q += 8;
        } while (i < 20);
    }
}
