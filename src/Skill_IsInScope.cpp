extern "C" int SkillData_Get16(int, int);
extern "C" int UseScope_Matches(int, int);

extern "C" int Skill_IsInScope(int p0, int p1)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 530) == 0) {
        return 0;
    }
    int r0 = SkillData_Get16(p0, (p0 < 530));
    int r1 = UseScope_Matches(p1, r0);
    return r1;
}
