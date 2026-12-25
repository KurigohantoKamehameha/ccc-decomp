#include "game/int_ring.h"
#include "game/int_ring_funcs.h"
#include "game/int_ring_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

void *IntRing_Ctor(void *arg0)
{
    (*(int **)((char *)arg0 + 0xC)) = (int *)&IntRing_vtable;
    (*(int *)((char *)arg0 + 0)) = 0;
    (*(int *)((char *)arg0 + 4)) = 0;
    (*(int *)((char *)arg0 + 8)) = 0;
    return arg0;
}

void IntRing_Dtor(IntRing *intRing, int f)
{
    if (intRing) {
        intRing->vtable = (int)((void *)IntRing_vtable);
        IntRing_Clear(intRing);
        if (f & 1)
            Mem_Free(intRing);
    }
}

int IntRing_NewOrFail(IntRing *intRing, int p1)
{
    if (p1 == 0) {
        return 0;
    }
    if ((*(int *)&intRing->data) != 0) {
        return 0;
    }
    intRing->size = p1;
    int r0 = (int)Mem_NewArray((p1 << 2));
    (*(int *)&intRing->data) = r0;
    return (r0 != 0);
}

void IntRing_Clear(void *arg0)
{
    int temp_a0;

    temp_a0 = (*(int *)((char *)arg0 + 0));
    if (temp_a0 != 0) {
        Mem_FreeHeap3((void *)temp_a0);
        (*(int *)((char *)arg0 + 0)) = 0;
    }
    (*(int *)((char *)arg0 + 4)) = 0;
}

struct S3;
struct S2;

struct S3 {
    int items[1];
};

struct S2 {
    int value;
};

int IntRing_Set(IntRing *intRing, int *p1, int p2)
{
    if (((S3 *)intRing->data) == 0) {
        return 0;
    }
    if (((unsigned int)p2 < (unsigned int)intRing->size) == 0) {
        return 0;
    }
    ((S3 *)intRing->data)->items[p2] = ((S2 *)p1)->value;
    return 0x1;
}

int IntRing_Get(IntRing *intRing, int *out, unsigned int i)
{
    if (intRing->data && i < intRing->size) {
        *out = intRing->data[i];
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
        int r = abs(intRing->index) % ((unsigned int)intRing->size);
        intRing->index = -r;
    } else {
        intRing->index = intRing->index % ((unsigned int)intRing->size);
    }
}

void IntRing_RotateBack(IntRing *intRing)
{
    if (!intRing->data) {
        return;
    }
    int n = ((unsigned int)intRing->size) - 1;
    int last = intRing->data[n];
    for (int i = n; i > 0; i--) {
        intRing->data[i] = intRing->data[i - 1];
    }
    intRing->data[0] = last;
    intRing->index--;
    if (intRing->index < 0) {
        int r = abs(intRing->index) % ((unsigned int)intRing->size);
        intRing->index = -r;
    } else {
        intRing->index = intRing->index % ((unsigned int)intRing->size);
    }
}

int IntRing_GetOffset(IntRing *intRing)
{
    return intRing->index;
}
