// Names can be typed with a keyboard where the game shows its table of characters.
#ifndef PORT_NAME_TYPING_H
#define PORT_NAME_TYPING_H

#include "game/name_entry.h"

enum NameTypingField {
    NAME_TYPING_NONE,
    NAME_TYPING_NAME,
    NAME_TYPING_NICK
};

// Called before the screen reads its buttons, with what is being entered. Nothing is typed until the screen is ready.
void NameTyping_Update(NameEntry *entry, NameTypingField field, bool isReady);
// The table of characters and the help for its buttons are only there for a gamepad.
bool NameTyping_HidesTable(void);
void NameTyping_Draw(NameEntry *entry);
void NameTyping_Close(void);

#endif
