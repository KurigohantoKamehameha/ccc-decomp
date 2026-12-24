#include "game/rng.h"
extern "C" int rand(void);
extern "C" int Chara_GetSkill(void *, int, bool, int);
extern "C" short SkillData_Get1A(int);
extern "C" int Chara_PickSkillCmd(void *a, int kind)
{
    int list[10];
    int result = 0;
    int n = 0;
    for (int i = 0; i < 10; i++) {
        list[i] = 0;
        int id = Chara_GetSkill(a, i, 1, 0);
        if (id != -1) {
            int ok = 0;
            if (kind == 0)
                ok = 1;
            else if (kind == 1 && SkillData_Get1A(id))
                ok = 1;
            else if (kind == 2 && !SkillData_Get1A(id))
                ok = 1;
            if (ok)
                list[n++] = i + 0x15;
        }
    }
    if (n > 0) {
        Rng r;
        result = list[r.Next() % n];
    }
    return result;
}
