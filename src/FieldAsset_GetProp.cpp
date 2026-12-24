typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
int PropTable_Get(int);
extern s32 g_PropCount;

s32 FieldAsset_GetProp(s32 arg0)
{
    if (arg0 < g_PropCount) {
        return PropTable_Get(arg0);
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
