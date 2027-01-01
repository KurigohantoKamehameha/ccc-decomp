#include "game/ref.h"
#include "game/unsized.h"
struct Params { int f[8]; };
struct Config { int count; REF(int) params; int f08, f0C, f10; };
struct Object { int count; int params[8]; int f24[6]; int f3C, f40; REF(void) list; int f48; };
extern const char D_08A241B4[UNSIZED], D_08A24188[UNSIZED];
extern struct { int kind; } D_08AF1530;
extern int func_0897DFD8(struct Config *);
extern void func_08984A78(int, const char *, int);
extern void func_089848EC(int, const char *);
extern void func_08984B70(void *, int, void *);
extern void *func_08984B80(void *, int, int);
extern int func_0897DBF8();
extern void *func_0897DC00(int, int, void *, int);

struct Object *func_0897E058(struct Config *config, void *work, int size)
{
    int heap[4];
    struct Object *object;
    int needed = func_0897DFD8(config);
    int kind, bytes;
    int *params;
    if (needed <= 0)
        return 0;
    if (work == 0 || size < needed) {
        func_08984A78(0, D_08A241B4, -2);
        return 0;
    }
    func_08984B70(work, needed, heap);
    object = (struct Object *)func_08984B80(heap, 0x4C, 8);
    object->count = config->count;
    params = config->params;
    object->params[0] = params[0];
    object->params[1] = params[1];
    object->params[2] = params[2];
    object->params[3] = params[3];
    object->params[4] = params[4];
    object->params[5] = params[5];
    object->params[6] = params[6];
    object->params[7] = params[7];
    object->f3C = config->f0C;
    object->f40 = config->f10;
    object->f48 = 0;
    kind = D_08AF1530.kind;
    bytes = func_0897DBF8();
    object->list = func_0897DC00(config->count, kind, func_08984B80(heap, bytes, 8), bytes);
    if (object->list == 0) {
        func_089848EC(0, D_08A24188);
        return 0;
    }
    return object;
}
