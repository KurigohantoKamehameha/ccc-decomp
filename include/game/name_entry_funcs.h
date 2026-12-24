#ifndef GAME_NAME_ENTRY_FUNCS_H
#define GAME_NAME_ENTRY_FUNCS_H

struct MethodPtr;
struct NameEntry;
struct NameRequest;
struct NameScreen;
struct ScreenState;
struct ScreenStateRef;

extern "C" {
void NameEntry_CallState(const void *f, NameEntry *nameEntry);
void NameEntry_Close(void);
void NameEntry_DeleteFamilyNameChar(NameEntry *screen);
void NameEntry_DeleteGivenNameChar(NameScreen *screen);
void NameEntry_DeleteNickChar(NameScreen *screen);
void NameEntry_Draw(NameEntry *entry);
void NameEntry_DrawGender(NameEntry *menu);
void NameEntry_DrawName(NameEntry *menu);
void NameEntry_DrawNick(NameEntry *menu);
void NameEntry_DrawTable(NameEntry *entry, bool a, void *b);
void NameEntry_Dtor(char *self, int flags);
unsigned int NameEntry_FindKanjiRow(NameEntry *entry, const char *key, unsigned int *out);
char *NameEntry_GetPressedKanji(NameEntry *menu);
int NameEntry_GetScrollRows(NameEntry *entry);
char *NameEntry_GetTabPart(NameEntry *nameEntry, int i);
char *NameEntry_GetTableChar(NameEntry *entry, int mode);
bool NameEntry_HasFamilyName(NameEntry *entry);
bool NameEntry_HasGivenName(NameEntry *entry);
bool NameEntry_HasNick(NameEntry *entry);
int NameEntry_IsDone(void);
void NameEntry_LoadAssets(NameEntry *entry);
void NameEntry_MoveFamilyNameCursorLeft(NameEntry *entry);
void NameEntry_MoveFamilyNameCursorRight(NameEntry *screen);
void NameEntry_MoveGivenNameCursorLeft(NameEntry *entry);
void NameEntry_MoveGivenNameCursorRight(NameEntry *screen);
void NameEntry_MoveNickCursorLeft(NameEntry *entry);
void NameEntry_MoveNickCursorRight(NameEntry *screen);
int NameEntry_Open(void);
int NameEntry_PrevStateRefEquals(void *arg0, const MethodPtr *methodPtr);
void NameEntry_RestoreState(void *sArg);
void NameEntry_SetDefaultNames(NameScreen *screen);
void NameEntry_SetParam(void *, NameRequest *);
void NameEntry_SetPhase(ScreenState *screenState, int x);
void NameEntry_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
int NameEntry_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void NameEntry_StaticInit(void);
void NameEntry_Unload(NameEntry *entry);
void NameEntry_Update(NameEntry *entry);
int NameEntry_UpdateButtons(NameEntry *entry, int locked, int se);
void NameEntry_UpdateConfirm(NameEntry *nameEntry);
void NameEntry_UpdateFinish(void *sArg);
void NameEntry_UpdateMessage(void *screen);
void NameEntry_UpdateName(void *entry);
void NameEntry_UpdateNick(NameEntry *menu);
void NameEntry_UpdateOpen(NameEntry *nameEntry);
void NameEntry_UpdateTextColors(NameEntry *entry);
void NameEntry_WriteFamilyNameChar(NameEntry *entry, const char *character);
void NameEntry_WriteGivenNameChar(NameEntry *screen, const char *ch);
void NameEntry_WriteNickChar(NameEntry *screen, const char *ch);
}

#endif
