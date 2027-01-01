#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
struct Heap { int f00, f04, f08; };
struct Object { REF(struct Heap) heap; struct Heap copy; int arg; int f14[8]; int f34; int f38[8]; REF(void) work; int f5C; };
extern int D_08AF2A60;
extern const char D_08A2596C[UNSIZED], D_08A25978[UNSIZED], D_08A25980[UNSIZED], D_08A25988[UNSIZED], D_08A25994[UNSIZED];
extern void *memset(void *, int, UAddr);
extern void func_08984A78(int, const char *, int);
extern void *func_0898707C(struct Heap *, int, const char *, int, int);
extern void *func_08986D94(void *, int);
extern int func_089876B0(Addr, int);
extern int func_08987D10(struct Object *, void *, int, void *, void *, Addr, int, struct Heap *, int);
extern void func_08986F98(struct Object *);

struct Object *func_08986DBC(struct Heap *heap, int arg, int data, int size)
{
    struct Object *object;
    void *memory, *columns;
    int count, bytes;
    if (heap == 0) {
        func_08984A78(0, D_08A2596C, -2);
        return 0;
    }
    memory = func_0898707C(heap, 0x60, D_08A25978, 0x10, arg);
    if (memory == 0) {
        if (D_08AF2A60 != 0)
            func_08984A78(0, D_08A25994, -3);
        return 0;
    }
    memset(memory, 0, 0x60);
    object = (struct Object *)func_08986D94(memory, 0x10);
    count = func_089876B0(data, size);
    bytes = count * 0x28;
    columns = func_0898707C(heap, bytes, D_08A25980, 0x10, arg);
    if (columns == 0) {
        object->work = memory;
        object->heap = &object->copy;
        object->copy = *heap;
        object->arg = arg;
        object->f34 = 0;
        object->f5C = 0;
        func_08986F98(object);
        if (D_08AF2A60 != 0)
            func_08984A78(0, D_08A25988, -3);
        return 0;
    }
    memset(columns, 0, bytes);
    if (func_08987D10(object, memory, count, func_08986D94(columns, 0x10), columns, data, size, heap, arg) == 0) {
        func_08986F98(object);
        return 0;
    }
    return object;
}
