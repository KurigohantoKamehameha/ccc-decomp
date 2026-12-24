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

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void FieldObj_Delete(void *);
void FieldObj_UpdateMove(void *);
s32 FieldObj_Update(void *);
extern s32 g_GameState;
extern s32 g_FieldObjLists;

void FieldObj_UpdateAll(void)
{
    s32 *var_s5;
    s32 temp_a0_2;
    s32 var_s6;
    void *temp_a0;
    void *temp_s3;
    void *var_s4;

    var_s6 = 0;
    var_s5 = &g_FieldObjLists;
    do {
        temp_a0 = *var_s5 + 0x230;
        var_s4 = M2C_FIELD(temp_a0, void **, 4);
        if (var_s4 != temp_a0) {
            do {
                temp_s3 = M2C_FIELD(var_s4, void **, 0);
                temp_a0_2 = M2C_FIELD(temp_s3, s32 *, 0xEC);
                var_s4 = M2C_FIELD(var_s4, void **, 4);
                if (!(temp_a0_2 & 0x8000) && (!(temp_a0_2 & 0x100000) || (g_GameState == 0)) &&
                    !(temp_a0_2 & 0x10000)) {
                    FieldObj_UpdateMove(temp_s3);
                    if (FieldObj_Update(temp_s3) == 0) {
                        FieldObj_Delete(temp_s3);
                    }
                }
            } while (var_s4 != (*var_s5 + 0x230));
        }
        var_s6 += 1;
        var_s5 += 1;
    } while (var_s6 < 4);
}

#ifdef __cplusplus
}
#endif
