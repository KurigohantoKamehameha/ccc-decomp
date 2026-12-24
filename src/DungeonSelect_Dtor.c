#include "game/save.h"
#include "game/dungeon_select.h"
#include "game/layout.h"
extern char DungeonSelect_vtable[1];
void Field_RequestArea(int, int); void FieldUi_Enable(void); void Field_RunScript(int); void GameState_Set(int); void FadeRect_Dtor(void *, int); void PopupDialog_Dtor(void *, int); void Layout_Dtor(Layout *, int); void DungeonSelectState_Dtor(void *, int); void Layout_Delete(Layout *, int); void List_Release(void *, int); void Mem_Free(void *);
void DungeonSelect_Dtor(struct DungeonSelect *o, int flag){ if (o) { o->vtable = DungeonSelect_vtable; if (o->requestArea >= 0) Field_RequestArea(o->requestArea, o->requestEntry); else { FieldUi_Enable(); Field_RunScript(1); } GameState_Set(0); g_GameState.flags &= ~0x100000; FadeRect_Dtor(o->fade, 2); PopupDialog_Dtor(o->dialog, 2); Layout_Dtor(((char *)&o->popup), 2); DungeonSelectState_Dtor(o->state, 2); Layout_Delete(((char *)&o->main), 2); Layout_Delete(((char *)&o->background), 2); List_Release(o, 0); if (flag & 1) Mem_Free(o); } }
