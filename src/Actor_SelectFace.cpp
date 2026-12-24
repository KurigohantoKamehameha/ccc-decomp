#include "game/actor.h"

extern "C" {
extern int g_FaceShapeNames[4], g_FacePartsShapeNames[4];
int Model_FindMesh(Model *, int);
void Model_ShowMesh(Model *, int, int);
}

template <int *names> inline void ShowOnly(Model *model, int shape)
{
    if (Model_FindMesh(model, names[shape])) {
        for (int i = 0; i < 4; i++) {
            if (i != shape)
                Model_ShowMesh(model, names[i], 0);
        }
        Model_ShowMesh(model, names[shape], 1);
    }
}

extern "C" void Actor_SelectFace(Actor *actor, int shape)
{
    if (shape >= 0 && shape < 4) {
        ShowOnly<g_FaceShapeNames>(&actor->model, shape);
        ShowOnly<g_FacePartsShapeNames>(&actor->model, shape);
    }
}
