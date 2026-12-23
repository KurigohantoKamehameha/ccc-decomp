typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK RenderQueue_Select(M2C_UNK);
extern s32 **g_RenderQueue;
extern M2C_UNK D_FF9B9B9B;
extern M2C_UNK TrailStrip_DrawNow;

void TrailTask_Draw(s32 arg0) {
    s32 *temp_a0;
    s32 *temp_a2;

    RenderQueue_Select(1);
    temp_a2 = *g_RenderQueue;
    M2C_FIELD(temp_a2, s32 *, 0) = 0x1C;
    M2C_FIELD(temp_a2, M2C_UNK **, 4) = &D_FF9B9B9B;
    *g_RenderQueue += 2;
    **g_RenderQueue = 0;
    temp_a0 = *g_RenderQueue;
    M2C_FIELD(temp_a0, s32 *, 0) = 0x1B;
    M2C_FIELD(temp_a0, M2C_UNK **, 4) = &TrailStrip_DrawNow;
    M2C_FIELD(temp_a0, s32 *, 8) = (s32) (arg0 + 0x50);
    *g_RenderQueue += 3;
    **g_RenderQueue = 0;
}

#ifdef __cplusplus
}
#endif
