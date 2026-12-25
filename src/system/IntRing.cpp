#include "game/int_ring.h"
#include "game/int_ring_funcs.h"
#include "game/int_ring_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

void *IntRing_Ctor(void *intRing)
{
    (*(int **)((char *)intRing + 0xC)) = (int *)&IntRing_vtable;
    (*(int *)((char *)intRing + 0)) = 0;
    (*(int *)((char *)intRing + 4)) = 0;
    (*(int *)((char *)intRing + 8)) = 0;
    return intRing;
}

void IntRing_Dtor(IntRing *intRing, int flag)
{
    if (intRing) {
        intRing->vtable = (int)((void *)IntRing_vtable);
        IntRing_Clear(intRing);
        if (flag & 1)
            Mem_Free(intRing);
    }
}

int IntRing_NewOrFail(IntRing *intRing, int size)
{
    if (size == 0) {
        return 0;
    }
    if ((*(int *)&intRing->data) != 0) {
        return 0;
    }
    intRing->size = size;
    int data = (int)Mem_NewArray((size << 2));
    (*(int *)&intRing->data) = data;
    return (data != 0);
}

void IntRing_Clear(void *intRing)
{
    int data;

    data = (*(int *)((char *)intRing + 0));
    if (data != 0) {
        Mem_FreeHeap3((void *)data);
        (*(int *)((char *)intRing + 0)) = 0;
    }
    (*(int *)((char *)intRing + 4)) = 0;
}

struct S3;
struct S2;

struct S3 {
    int items[1];
};

struct S2 {
    int value;
};

int IntRing_Set(IntRing *intRing, int *value, int index)
{
    if (((S3 *)intRing->data) == 0) {
        return 0;
    }
    if (((unsigned int)index < (unsigned int)intRing->size) == 0) {
        return 0;
    }
    ((S3 *)intRing->data)->items[index] = ((S2 *)value)->value;
    return 0x1;
}

int IntRing_Get(IntRing *intRing, int *out, unsigned int index)
{
    if (intRing->data && index < intRing->size) {
        *out = intRing->data[index];
        return 1;
    }
    return 0;
}

int IntRing_GetSize(IntRing *intRing)
{
    return intRing->size;
}

void IntRing_RotateForward(IntRing *intRing)
{
    if (!intRing->data) {
        return;
    }
    int first = intRing->data[0];
    for (unsigned int i = 0; i < ((unsigned int)intRing->size) - 1; i++) {
        int *p = &intRing->data[i];
        p[0] = p[1];
    }
    intRing->data[((unsigned int)intRing->size) - 1] = first;
    intRing->index++;
    if (intRing->index < 0) {
        int rem = abs(intRing->index) % ((unsigned int)intRing->size);
        intRing->index = -rem;
    } else {
        intRing->index = intRing->index % ((unsigned int)intRing->size);
    }
}

void IntRing_RotateBack(IntRing *intRing)
{
    if (!intRing->data) {
        return;
    }
    int lastIndex = ((unsigned int)intRing->size) - 1;
    int last = intRing->data[lastIndex];
    for (int i = lastIndex; i > 0; i--) {
        intRing->data[i] = intRing->data[i - 1];
    }
    intRing->data[0] = last;
    intRing->index--;
    if (intRing->index < 0) {
        int rem = abs(intRing->index) % ((unsigned int)intRing->size);
        intRing->index = -rem;
    } else {
        intRing->index = intRing->index % ((unsigned int)intRing->size);
    }
}

int IntRing_GetOffset(IntRing *intRing)
{
    return intRing->index;
}
