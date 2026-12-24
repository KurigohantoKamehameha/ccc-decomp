#include "game/model.h"

extern "C" int Mem_FreeHeap3(int);
extern "C" int Model_FreeMaterialTweens(Model *);
extern "C" int Model_FreeBoneTweens(Model *);

extern "C" void Model_ReleaseDrawLists(Model *p0)
{
    if (!(((int)p0->materialBuffer) == 0)) {
        Mem_FreeHeap3(((int)p0->materialBuffer));
        p0->materialBuffer = (void *)(0);
    }
    if (!(((int)p0->materials) == 0)) {
        Model_FreeMaterialTweens(p0);
        Mem_FreeHeap3(((int)p0->materials));
        p0->materials = (void *)(0);
    }
    if (!(((int)p0->bones) == 0)) {
        Mem_FreeHeap3(((int)p0->bones));
        p0->bones = (void *)(0);
    }
    if (!(((int)p0->boneBuffer) == 0)) {
        Mem_FreeHeap3(((int)p0->boneBuffer));
        p0->boneBuffer = (void *)(0);
    }
    if (!(((int)p0->partBuffer) == 0)) {
        Mem_FreeHeap3(((int)p0->partBuffer));
        p0->partBuffer = (void *)(0);
    }
    if (!(((int)p0->parts) == 0)) {
        Model_FreeBoneTweens(p0);
        Mem_FreeHeap3(((int)p0->parts));
        p0->parts = (void *)(0);
    }
    p0->flags = (p0->flags & -33);
    return;
}
