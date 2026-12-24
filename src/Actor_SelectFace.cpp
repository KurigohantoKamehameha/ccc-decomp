#include "game/actor.h"

extern "C" {
extern int g_FaceShapeNames[4], g_FacePartsShapeNames[4];
int Model_FindMesh(void *, int);
void Model_ShowMesh(void *, int, int);
}
template<int *names> inline void Pick(void *model, int k)
{
    if (Model_FindMesh(model, names[k])) {
        for (int i = 0; i < 4; i++) if (i != k) Model_ShowMesh(model, names[i], 0);
        Model_ShowMesh(model, names[k], 1);
    }
}
extern "C" void Actor_SelectFace(Actor *actor, int k)
{
    if (k >= 0 && k < 4) {
        Pick<g_FaceShapeNames>(((char *)&actor->resource), k);
        Pick<g_FacePartsShapeNames>(((char *)&actor->resource), k);
    }
}
