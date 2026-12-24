extern "C" {
short SkillData_Get04(int);
short SkillData_Get0E(int);
short SkillData_Get26(int);
short SkillData_Get0C(int);

int Skill_GetIcon(int id)
{
    int r;
    if (id == 999) {
        r = 0x1340049;
    } else {
        int t = SkillData_Get04(id);
        int k, c;
        SkillData_Get0E(id);
        k = SkillData_Get26(id);
        c = SkillData_Get0C(id);
        if (t == 4) {
            if (k == 4)
                r = 0x1340003;
            else if (c == 0)
                r = 0x1340000;
            else
                r = 0x1340002;
        } else if (t == 3)
            r = 0x134004A;
        else if (t == 2)
            r = 0x1340048;
        else
            r = 0x1340047;
    }
    return r;
}
}
