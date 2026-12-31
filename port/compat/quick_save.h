// Autosaves after a change of area, quick saves and quick loads. They have places of their own, so no save of the player is touched.
#ifndef PORT_QUICK_SAVE_H
#define PORT_QUICK_SAVE_H

#ifdef __cplusplus
extern "C" {
#endif

// Called for every step in an area. The menu can be opened only while the player is free to walk.
void QuickSave_Update(int area, bool canOpenMenu);
// A save was loaded: the area it starts in needs no autosave.
void QuickSave_NoteLoaded(void);

#ifdef __cplusplus
}
#endif

#endif
