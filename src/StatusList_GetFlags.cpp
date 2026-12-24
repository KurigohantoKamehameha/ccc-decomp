#include "game/funcs.h"
#include "game/actor_funcs.h"
extern "C" {
typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
s32 Master_GetEquipSkill(s32, s32, M2C_UNK);
extern s32 g_StatusPool;
extern M2C_UNK g_GameState;
extern M2C_UNK g_StatusList;

inline void *inline_fn()
{
    return *((void **)(((s8 *)(&g_StatusList)) + 4));
}

s32 StatusList_GetFlags(void)
{
    s32 temp_s0;
    s32 temp_v0;
    s32 var_s1;
    s32 var_s2;
    void *temp_a2;
    void *var_a0;
    var_s1 = 0;
    if ((*((s32 *)(((s8 *)(&g_GameState)) + 4))) & 0x40) {
        temp_s0 = (s32)Actor_GetAt(0);
        if (g_StatusPool != 0) {
            var_a0 = inline_fn();
            if (var_a0 != (&g_StatusList)) {
                do {
                    temp_a2 = *((void **)(((s8 *)var_a0) + 0));
                    var_a0 = *((void **)(((s8 *)var_a0) + 4));
                    var_s1 |= *((s32 *)(((s8 *)temp_a2) + 0xC));
                } while (var_a0 != (&g_StatusList));
            }
        }
        var_s2 = 0;
        if (temp_s0 != 0) {
            do {
                temp_v0 = SkillData_Get12(Master_GetEquipSkill(temp_s0, var_s2, 2));
                switch (temp_v0) {
                    // The dead checks in this switch are needed for the match
                    if (1) {
                    case 0x6A:
                        var_s1 |= 0x40;
                        break;

                        if (var_s2) {
                        }
                    case 0x6C:
                        var_s1 |= 0x100;
                        break;
                    }
                case 0x6B:
                    var_s1 |= 0x80;
                    break;
                }

                var_s2 += 1;
            } while (var_s2 < 2);
        }
    }
    return var_s1;
}
}
