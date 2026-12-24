struct DungeonMenu;
extern "C" void Skill_IsBlocked(int);

extern "C" void DungeonMenu_IsSkillBlocked(DungeonMenu *dungeonMenu, int a)
{
    Skill_IsBlocked(a);
}
