extern "C" void Skill_IsBlocked(int);

extern "C" void DungeonMenu_IsSkillBlocked(void *o, int a)
{
    Skill_IsBlocked(a);
}
