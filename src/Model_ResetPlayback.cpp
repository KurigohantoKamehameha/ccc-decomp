extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
typedef s32 M2C_UNK;
void Model_SetMeshVisible(void *, int, int);
M2C_UNK Model_BuildBindPose(void *);
extern M2C_UNK D_FF9B9B9B;

void Model_ResetPlayback(void *arg0)
{
    long new_var;
    if ((*((s32 *)(((s8 *)arg0) + 4))) != 0) {
        *((s8 *)(((s8 *)arg0) + 0x1C0)) = 0;
        *((f32 *)(((s8 *)arg0) + 0x10C)) = 0.0f;
        *((f32 *)(((s8 *)arg0) + 0x14C)) = 0.0f;
        *((f32 *)(((s8 *)arg0) + 0x1A4)) = 0.0f;
        *((f32 *)(((s8 *)arg0) + 0x1B4)) = 0.0f;
        *((s8 *)(((s8 *)arg0) + 0x1C1)) = 0;
        *((s8 *)(((s8 *)arg0) + 0x1C2)) = 0;
        *((s8 *)(((s8 *)arg0) + 0x1C3)) = 0;
        *((f32 *)(((s8 *)arg0) + 0x128)) = 0.0f;
        *((f32 *)(((s8 *)arg0) + 0x12C)) = 0.0f;
        *((M2C_UNK **)(((s8 *)arg0) + 0x1E0)) = &D_FF9B9B9B;
        new_var = 0xFF;
        *((s8 *)(((s8 *)arg0) + 0x144)) = new_var;
        *((s32 *)(((s8 *)arg0) + 0)) = (s32)((*((s32 *)(((s8 *)arg0) + 0))) | 0x40);
        Model_SetMeshVisible(arg0, 0, 1);
        Model_BuildBindPose(arg0);
    }
}
}
