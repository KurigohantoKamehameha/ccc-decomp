#ifndef GAME_NAME_ENTRY_FUNCS_H
#define GAME_NAME_ENTRY_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct NameEntry NameEntry;
typedef struct NameRequest NameRequest;
typedef struct NameScreen NameScreen;

#ifdef __cplusplus
extern "C" {
#endif
void NameEntry_CallState(const void *state, NameEntry *nameEntry);
void NameEntry_Close(void);
void NameEntry_DeleteFamilyNameChar(NameEntry *entry);
void NameEntry_DeleteGivenNameChar(NameScreen *screen);
void NameEntry_DeleteNickChar(NameScreen *screen);
void NameEntry_Draw(NameEntry *entry);
void NameEntry_DrawGender(NameEntry *menu);
void NameEntry_DrawName(NameEntry *menu);
void NameEntry_DrawNick(NameEntry *menu);
void NameEntry_Dtor(char *self, int flags);
unsigned int NameEntry_FindKanjiRow(NameEntry *entry, const char *key, unsigned int *out);
char *NameEntry_GetPressedKanji(NameEntry *entry);
int NameEntry_GetScrollRows(NameEntry *entry);
const char *NameEntry_GetTabPart(NameEntry *nameEntry, int i);
char *NameEntry_GetTableChar(NameEntry *entry, int mode);
NameEntry *NameEntry_Init(NameEntry *s);
Addr NameEntry_IsOpen(void);
void NameEntry_LoadAssets(NameEntry *entry);
void NameEntry_MoveFamilyNameCursorLeft(NameEntry *entry);
void NameEntry_MoveFamilyNameCursorRight(NameEntry *entry);
void NameEntry_MoveGivenNameCursorLeft(NameEntry *entry);
void NameEntry_MoveGivenNameCursorRight(NameEntry *entry);
void NameEntry_MoveNickCursorLeft(NameEntry *entry);
void NameEntry_MoveNickCursorRight(NameEntry *entry);
int NameEntry_Open(void);
void NameEntry_RestoreState(void *stateArg);
void NameEntry_SetDefaultNames(NameScreen *screen);
void NameEntry_SetParam(ScreenState *state, NameRequest *v);
void NameEntry_SetPhase(ScreenState *screenState, int x);
void NameEntry_StaticInit(void);
void NameEntry_Unload(NameEntry *entry);
void NameEntry_Update(NameEntry *entry);
int NameEntry_UpdateButtons(NameEntry *entry, int locked, int se);
void NameEntry_UpdateConfirm(NameEntry *nameEntry);
void NameEntry_UpdateFinish(NameEntry *entry);
void NameEntry_UpdateGender(NameEntry *nameEntry);
void NameEntry_UpdateListScroll(NameEntry *entry);
void NameEntry_UpdateMessage(NameEntry *entry);
void NameEntry_UpdateName(NameEntry *entry);
void NameEntry_UpdateNick(NameEntry *menu);
void NameEntry_UpdateOpen(NameEntry *nameEntry);
void NameEntry_UpdateTextColors(NameEntry *entry);
void NameEntry_WriteFamilyNameChar(NameEntry *entry, const char *character);
void NameEntry_WriteGivenNameChar(NameEntry *entry, const char *character);
void NameEntry_WriteNickChar(NameEntry *entry, const char *character);
#ifdef __cplusplus
void NameEntry_DrawTable(NameEntry *entry, bool unusedOpen, void *unusedOffset);
bool NameEntry_HasFamilyName(NameEntry *entry);
bool NameEntry_HasGivenName(NameEntry *entry);
bool NameEntry_HasNick(NameEntry *entry);
bool NameEntry_IsPrevState(ScreenState *state, ScreenStateFunc method);
bool NameEntry_IsState(ScreenState *state, ScreenStateFunc method);
bool NameEntry_PrevStateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
void NameEntry_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void NameEntry_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool NameEntry_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
bool NameEntry_UpdateCursor(NameEntry *entry);
}
#endif

#endif
