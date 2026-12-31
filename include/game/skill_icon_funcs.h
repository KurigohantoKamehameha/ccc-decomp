#ifndef GAME_SKILL_ICON_FUNCS_H
#define GAME_SKILL_ICON_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct SkillIcon SkillIcon;

#ifdef __cplusplus
extern "C" {
#endif
void SkillIcon_CallState(const void *state, void *icon);
SkillIcon *SkillIcon_Ctor(SkillIcon *icon);
void SkillIcon_Draw(SkillIcon *icon);
void SkillIcon_Dtor(SkillIcon *icon, int flags);
void SkillIcon_FieldHide(SkillIcon *icon);
void SkillIcon_FieldShow(SkillIcon *icon);
Addr SkillIcon_Get(void);
void SkillIcon_PlayIn(SkillIcon *icon);
void SkillIcon_PlayOut(SkillIcon *icon);
void SkillIcon_RequestFromDialog(SkillIcon *icon);
void SkillIcon_RequestFromFrame(SkillIcon *icon);
void SkillIcon_RequestFromNamePlate(SkillIcon *icon);
void SkillIcon_ScriptHide(SkillIcon *icon);
void SkillIcon_ScriptShow(SkillIcon *icon);
void SkillIcon_StateNone(void);
void SkillIcon_StaticInit(void);
void SkillIcon_Update(SkillIcon *icon);
#ifdef __cplusplus
bool SkillIcon_Create(void);
void SkillIcon_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void SkillIcon_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
}
#endif

#endif
