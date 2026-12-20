typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void * FileBuf_Ctor(void *);
void * Surface_Ctor(void *);
void Surface_SetResource(void *, int);
void * List_Init(void *, int);
extern s32 D_089BB8A8;
extern M2C_UNK D_08A2CE00;

void *DayResult_Ctor(void *arg0) {
    void *temp_s1;

    List_Init(arg0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x44) = &D_08A2CE00;
    temp_s1 = ((void *)((s8 *)arg0 + 0x50));
    Surface_Ctor(temp_s1);
    FileBuf_Ctor(((void *)((s8 *)arg0 + 0xB8)));
    M2C_FIELD(arg0, s32 *, 0xA0) = 0;
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
    M2C_FIELD(arg0, s32 *, 0xAC) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
    M2C_FIELD(arg0, s32 *, 0xA8) = -1;
    M2C_FIELD(arg0, s32 *, 0xB0) = 0;
    Surface_SetResource(temp_s1, -1);
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    M2C_FIELD(arg0, s32 *, 0x78) = 0xE;
    M2C_FIELD(arg0, s32 *, 0x88) = 1;
    M2C_FIELD(arg0, s32 *, 0x84) = (s32) (M2C_FIELD(arg0, s32 *, 0x84) | D_089BB8A8);
    return arg0;
}

#ifdef __cplusplus
}
#endif
