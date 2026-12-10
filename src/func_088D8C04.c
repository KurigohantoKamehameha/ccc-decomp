typedef struct Slot { int id; char pad4[0x40]; unsigned int flags; } Slot;
typedef struct Ev { int busy; char pad4[0x1C0 - 4]; void *res; } Ev;
extern unsigned int D_089BB8A4;
int func_088D6718(void *res, int a);
Slot *func_088D6790(void *res, int i);
void func_088D8C04(Ev *e, int id)
{
    if (func_088D6718(e->res, 2) > 0) {
        int i;
        for (i = 0; i < 10; i++) {
            if (func_088D6790(e->res, i)->id == id && func_088D6790(e->res, i)->id >= 0) {
                Slot *sl = func_088D6790(e->res, i);
                sl->flags |= D_089BB8A4;
                break;
            }
        }
    }
}
