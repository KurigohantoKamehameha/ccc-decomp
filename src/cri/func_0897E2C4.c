#include "game/ref.h"

struct Device { unsigned kind; int f04[14]; int f3C, f40, f44; REF_FUNCTION(int, query, (int, unsigned *, int *)); };
extern REF(struct Device) D_08AF1510[8];
extern int func_0897E270(struct Device *, int);

static inline void ask(struct Device *device, int path, unsigned *kind, int *size)
{
    struct { unsigned kind; int size; } found;
    if (device->query == 0) {
        *kind = device->kind;
        *size = device->f3C;
        return;
    }
    found.size = 0;
    found.kind = device->kind;
    if (device->query(path, &found.kind, &found.size) != 0) {
        found.kind = device->kind;
        found.size = device->f3C;
    } else {
        if (found.kind >= 8)
            found.kind = device->kind;
        if (found.size == 0)
            found.size = device->f3C;
    }
    *kind = found.kind;
    *size = found.size;
}

int func_0897E2C4(int path, unsigned *kind, int *size)
{
    struct Device *device;
    device = D_08AF1510[7];
    if (func_0897E270(device, path) == 0) {
        device = D_08AF1510[6];
        if (func_0897E270(device, path) == 0) {
            device = D_08AF1510[5];
            if (func_0897E270(device, path) == 0) {
                device = D_08AF1510[4];
                if (func_0897E270(device, path) == 0) {
                    device = D_08AF1510[3];
                    if (func_0897E270(device, path) == 0) {
                        device = D_08AF1510[2];
                        if (func_0897E270(device, path) == 0) {
                            device = D_08AF1510[1];
                            if (func_0897E270(device, path) == 0) {
                                device = D_08AF1510[0];
                                func_0897E270(device, path);
                            }
                        }
                    }
                }
            }
        }
    }
    if (device == 0)
        return 0;
    ask(device, path, kind, size);
    return 1;
}
