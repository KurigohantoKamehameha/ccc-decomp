#ifndef GAME_SKILL_ICON_FUNCS_H
#define GAME_SKILL_ICON_FUNCS_H

struct MethodPtr;
struct ScreenStateRef;
struct SkillIcon;

extern "C" {
void SkillIcon_CallState(const void *f, void *o);
bool SkillIcon_Create(void);
SkillIcon *SkillIcon_Ctor(SkillIcon *icon);
void SkillIcon_Draw(SkillIcon *icon);
void SkillIcon_Dtor(SkillIcon *icon, int f);
void SkillIcon_FieldHide(SkillIcon *icon);
void SkillIcon_FieldShow(SkillIcon *icon);
int SkillIcon_Get(void);
void SkillIcon_PlayIn(void *arg0);
void SkillIcon_PlayOut(SkillIcon *icon);
void SkillIcon_RequestFromDialog(SkillIcon *icon);
void SkillIcon_RequestFromFrame(SkillIcon *icon);
void SkillIcon_RequestFromNamePlate(SkillIcon *icon);
void SkillIcon_ScriptHide(SkillIcon *icon);
void SkillIcon_ScriptShow(SkillIcon *icon);
void SkillIcon_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
void SkillIcon_StateNone(void);
void SkillIcon_StaticInit(void);
void SkillIcon_Update(SkillIcon *icon);
}

#endif
