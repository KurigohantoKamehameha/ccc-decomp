extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK g_SkillIconText;
void SkillIcon_StaticInit(void)
{
  s32 *new_var;
  new_var = (s32 *) (((s8 *) (&g_SkillIconText)) + 0);
  *((s32 *) (((s8 *) (&g_SkillIconText)) + 0)) = 0;
  *((s32 *) (((s8 *) (&g_SkillIconText)) + 4)) = 0;
}

}
