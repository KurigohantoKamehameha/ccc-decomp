#include "game/field_scene_funcs.h"

extern "C" void *g_FieldScene;

void FieldScene_CloseCurrent(int arg0, int arg1, int arg2, int arg3)
{
    if (g_FieldScene)
        FieldScene_Close((int)g_FieldScene);
}
