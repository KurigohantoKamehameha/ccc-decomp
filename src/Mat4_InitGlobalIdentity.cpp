#include "game/mat4_funcs.h"

extern "C" {
extern float g_IdentityMatrix[16];

void Mat4_InitGlobalIdentity(void)
{
    Mat4_Set((Mat4A *)g_IdentityMatrix, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        1.0f);
}
}
