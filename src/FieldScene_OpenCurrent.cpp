#include "game/field_scene_funcs.h"

extern "C" void *g_FieldScene;

void FieldScene_OpenCurrent(void)
{
    if (g_FieldScene)
        FieldScene_Open((FieldScene *)g_FieldScene);
}
