extern "C" int rand(void);
struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next() { state = state * 0x343FDu + 0x269EC3u; return (state >> 16) & 0x7FFF; }
};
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
        Random r;
        result = list[r.Next() % n];
    }
    return result;
}
