typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void func_088715E8(void *);
void * List_Init(void *, int);
M2C_UNK List_PushBack(s32, void *);
extern void *D_08A28760;
extern s32 D_08A29A48;
extern M2C_UNK D_08A2C558;

void *func_0887151C(void *arg0) {
    List_Init(arg0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x44) = &D_08A2C558;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    List_PushBack(D_08A29A48, arg0);
    func_088715E8(arg0);
    D_08A28760 = arg0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
