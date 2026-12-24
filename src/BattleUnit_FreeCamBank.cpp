typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void CamBank_Delete(void *);
extern void *g_Camera;

void BattleUnit_FreeCamBank(void *arg0)
{
    M2C_FIELD(g_Camera, s32 *, 0x55C) = 0;
    CamBank_Delete(M2C_FIELD(arg0, void **, 0x12EC));
}

#ifdef __cplusplus
}
#endif
