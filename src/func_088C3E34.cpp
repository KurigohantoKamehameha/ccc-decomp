typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void * Layout_Init(void *);
void * List_Init(void *, int);
void func_0890F160(void *, int);
M2C_UNK List_PushBack(s32, void *);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);
extern s32 D_08A29A48;
extern M2C_UNK D_08A2CCE0;

void *func_088C3E34(void *arg0, s32 arg1) {
    List_Init(arg0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x44) = &D_08A2CCE0;
    Layout_Init(((void *)((s8 *)arg0 + 0x50)));
    M2C_FIELD(arg0, s32 *, 0xB0) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4) = arg1;
    memset(((void *)((s8 *)arg0 + 0xB8)), 0, 0x40);
    List_PushBack(D_08A29A48, arg0);
    func_0890F160(arg0, 7);
    return arg0;
}

#ifdef __cplusplus
}
#endif
