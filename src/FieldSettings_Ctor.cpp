extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;

void *FieldSettings_Ctor(void *self)
{
    int new_var;
    new_var = -1;
    *((s32 *)(((s8 *)self) + 0)) = 0;
    *((f32 *)(((s8 *)self) + 4)) = 0.0f;
    *((f32 *)(((s8 *)self) + 8)) = 0.0f;
    *((s32 *)(((s8 *)self) + 0xC)) = 0;
    *((s32 *)(((s8 *)self) + 0x10)) = 0;
    *((s32 *)(((s8 *)self) + 0x14)) = new_var;
    *((s32 *)(((s8 *)self) + 0x18)) = 0;
    *((f32 *)(((s8 *)self) + 0x1C)) = 0.0f;
    *((f32 *)(((s8 *)self) + 0x20)) = 0.0f;
    *((s32 *)(((s8 *)self) + 0x24)) = 0;
    *((s32 *)(((s8 *)self) + 0x28)) = -1;
    *((f32 *)(((s8 *)self) + 0x2C)) = 0.0f;
    *((f32 *)(((s8 *)self) + 0x30)) = 0.0f;
    *((s32 *)(((s8 *)self) + 0x34)) = 0;
    *((s32 *)(((s8 *)self) + 0x38)) = 0;
    *((s32 *)(((s8 *)self) + 0x3C)) = 0;
    *((s32 *)(((s8 *)self) + 0x40)) = 0;
    *((s32 *)(((s8 *)self) + 0x44)) = 0;
    return self;
}
}
