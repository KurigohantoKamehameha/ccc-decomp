typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Mem_FreeHeap3(s32);
M2C_UNK AssetTable_Clear();
extern s32 D_08A2B5F0;
extern s32 D_08A2B5F4;

void AssetTable_Destroy(void) {
    AssetTable_Clear();
    if (D_08A2B5F4 != 0) {
        Mem_FreeHeap3(D_08A2B5F4);
        D_08A2B5F4 = 0;
    }
    if (D_08A2B5F0 != 0) {
        Mem_FreeHeap3(D_08A2B5F0);
        D_08A2B5F0 = 0;
    }
    D_08A2B5F4 = 0;
    D_08A2B5F0 = 0;
}

#ifdef __cplusplus
}
#endif
