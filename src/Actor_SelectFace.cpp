#include "game/actor.h"

extern "C" {
extern int D_08A27478[4], D_08A27488[4];
int Model_FindMesh(void *, int);
void Model_ShowShape(void *, int, int);
}
template<int *names> inline void Pick(void *model, int k)
{
    if (Model_FindMesh(model, names[k])) {
        for (int i = 0; i < 4; i++) if (i != k) Model_ShowShape(model, names[i], 0);
        Model_ShowShape(model, names[k], 1);
    }
}
extern "C" void Actor_SelectFace(Actor *a, int k)
{
    if (k >= 0 && k < 4) {
        Pick<D_08A27478>(((char *)&a->resource), k);
        Pick<D_08A27488>(((char *)&a->resource), k);
    }
}
