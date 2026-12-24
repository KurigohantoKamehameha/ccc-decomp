#include "game/actor_funcs.h"
#include "game/master_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/status_list_funcs.h"
extern "C" {
extern int g_StatusPool;
extern int g_GameState;
extern int g_StatusList;

inline void *inline_fn()
{
    return *((void **)(((signed char *)(&g_StatusList)) + 4));
}

int StatusList_GetFlags(int arg0, int arg1, int arg2, int arg3)
{
    int temp_s0;
    int temp_v0;
    int var_s1;
    int var_s2;
    void *temp_a2;
    void *var_a0;
    var_s1 = 0;
    if ((*((int *)(((signed char *)(&g_GameState)) + 4))) & 0x40) {
        temp_s0 = (int)Actor_GetAt(0);
        if (g_StatusPool != 0) {
            var_a0 = inline_fn();
            if (var_a0 != (&g_StatusList)) {
                do {
                    temp_a2 = *((void **)(((signed char *)var_a0) + 0));
                    var_a0 = *((void **)(((signed char *)var_a0) + 4));
                    var_s1 |= *((int *)(((signed char *)temp_a2) + 0xC));
                } while (var_a0 != (&g_StatusList));
            }
        }
        var_s2 = 0;
        if (temp_s0 != 0) {
            do {
                temp_v0 = SkillData_Get12(Master_GetEquipSkill((Actor *)temp_s0, var_s2, 2));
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
