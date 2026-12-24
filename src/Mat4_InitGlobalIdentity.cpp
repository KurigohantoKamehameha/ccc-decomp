#include "game/mat4_funcs.h"
#include "game/mat4_globals.h"

extern "C" {

void Mat4_InitGlobalIdentity(void)
{
    Mat4_Set((Mat4A *)((float *)&g_IdentityMatrix), 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        1.0f);
}
}
