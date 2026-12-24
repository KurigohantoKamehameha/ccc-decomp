extern "C" int Actor_FindByKind(int);
extern "C" int Master_CountEquipSkills(int, int);
extern "C" int Player_GetSkillCount(void)
{
    int r0 = Actor_FindByKind(0);
    int r1 = Master_CountEquipSkills(r0, 1);
    return r1;
}
