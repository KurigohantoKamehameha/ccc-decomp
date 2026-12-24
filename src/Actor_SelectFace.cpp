#include "game/actor_funcs.h"
#include "game/model_funcs.h"

extern "C" {
extern int g_FaceShapeNames[4], g_FacePartsShapeNames[4];
}

template <int *names> inline void ShowOnly(Model *model, int shape)
{
    if (Model_FindMesh((int)model, (char *)names[shape])) {
        for (int i = 0; i < 4; i++) {
            if (i != shape)
                Model_ShowMesh(model, (const char *)names[i], 0);
        }
        Model_ShowMesh(model, (const char *)names[shape], 1);
    }
}

void Actor_SelectFace(Actor *actor, int shape)
{
    if (shape >= 0 && shape < 4) {
        ShowOnly<g_FaceShapeNames>(&actor->model, shape);
        ShowOnly<g_FacePartsShapeNames>(&actor->model, shape);
    }
}
