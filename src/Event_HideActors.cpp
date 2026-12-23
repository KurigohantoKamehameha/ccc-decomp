#define NULL 0
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void *Actor_GetAt(s32);
s32 ActorMgr_Count(M2C_UNK);
s32 CharaId_IsEnemy(s32);
M2C_UNK Event_AddHiddenActor(s32, void *);

void Event_HideActors(s32 arg0) {
    s32 temp_a0;
    s32 var_s2;
    void *temp_v0;

    var_s2 = 0;
loop_1:
    if (var_s2 < ActorMgr_Count(-1)) {
        temp_v0 = Actor_GetAt(var_s2);
        if ((temp_v0 != NULL) && (CharaId_IsEnemy(M2C_FIELD(temp_v0, s32 *, 0x14)) != 0)) {
            temp_a0 = M2C_FIELD(temp_v0, s32 *, 0x40);
            if (!(temp_a0 & 0x4000)) {
                M2C_FIELD(temp_v0, s32 *, 0x40) = (s32) (temp_a0 | 0x4000);
                Event_AddHiddenActor(arg0, temp_v0);
            }
        }
        var_s2 += 1;
        goto loop_1;
    }
}

#ifdef __cplusplus
}
#endif
