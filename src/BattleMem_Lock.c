#include "game/funcs.h"
typedef struct {
    void *data;
    int size;
    int used;
    unsigned int flags;
} Cache;

extern Cache D_08B64E50;
extern void *D_08A28470;
extern int D_08A28474;

extern int VolatileMem_IsLocked(void);
extern int VolatileMem_Lock(void **data, int *size);

int BattleMem_Lock(void)
{
    if (VolatileMem_IsLocked()) {
        return 1;
    }
    if (!VolatileMem_Lock(&D_08A28470, &D_08A28474)) {
    failure:
        return 0;
    }

    void *data = D_08A28470;
    int size = D_08A28474;
    if (!D_08B64E50.data) {
        if (data) {
            D_08B64E50.data = data;
            D_08B64E50.size = size;
            D_08B64E50.used = 0;
        } else {
            D_08B64E50.data = Mem_NewArray(size);
            if (D_08B64E50.data) {
                D_08B64E50.size = size;
                D_08B64E50.used = 0;
                D_08B64E50.flags |= 1;
            }
        }
    }

    unsigned char valid = D_08B64E50.data != 0;
    if (!(valid & 0xFF)) {
        goto failure;
    }
    return 1;
}
