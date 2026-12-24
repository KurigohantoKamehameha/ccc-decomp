#include "game/funcs.h"
#include "game/layout.h"
#include "game/skill_icon.h"
extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef s32 M2C_UNK;
void SkillIcon_FieldShow(void *);
void SkillIcon_FieldHide(void *);
void SkillIcon_PlayIn(void *);
void SkillIcon_PlayOut(void *);
void Layout_TryPlayMotion(Layout *, int, int, int);
int Layout_IsMotionStopAt(Layout *, int);
void SkillIcon_CallState(void *, int);
M2C_UNK Layout_Update(Layout *);
void SkillIcon_Update(SkillIcon *icon)
{
  unsigned int temp_a0;
  s32 temp_v0;
  Layout *temp_s1;
  SkillIcon_CallState((void *) ((char *)&icon->state), (s32) icon);
  temp_s1 = (Layout *) ((char *)&icon->layout);
  if (Layout_IsMotionStopAt(temp_s1, 9) != 0)
  {
    Layout_TryPlayMotion(temp_s1, 0xB, 0, 0);
  }
  temp_v0 = Field_Get();
  if (temp_v0 != 0)
  {
    if ((*((u8 *) (((s8 *) temp_v0) + 0x1F1))) != 0)
    {
      SkillIcon_FieldShow(icon);
    }
    else
    {
      SkillIcon_FieldHide(icon);
    }
  }
  temp_a0 = icon->flags;
  if ((temp_a0 & 0x20) || (temp_a0 & 8))
  {
    SkillIcon_PlayIn(icon);
  }
  else
    if ((temp_a0 & 0x10) || (temp_a0 & 0x40))
  {
    SkillIcon_PlayOut(icon);
  }
  Layout_Update(temp_s1);
}

}
