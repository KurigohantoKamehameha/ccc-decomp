#include "game/ref.h"
#include "game/addr.h"

struct Manager
{
    int unit;
    int count;
    int f8;
    int fC;
    REF(char) data;
    REF(char) end;
    REF(void) cs;
    char lock[0x4C];
    char items[4];
};
extern const char D_08A2545C[];
extern REF(const char) D_08AF28B4;
extern void *func_0898464C(void *, int, int);
extern void *criCs_Create(void *, int);

struct Manager *func_08984BEC(int size, int count, void *work, int workSize)
{
    struct Manager *manager;
    char *data;
    D_08AF28B4 = D_08A2545C;
    func_0898464C(work, 0, workSize);
    manager = (struct Manager *)(((UAddr)work + 7) / 8 * 8);
    manager->cs = criCs_Create(manager->lock, 0x48);
    if (manager->cs == 0)
        return 0;
    data = manager->items;
    manager->count = count;
    manager->data = data;
    manager->unit = (size + 7) / 8 * 8;
    data += manager->unit * count;
    manager->end = data;
    return manager;
}
