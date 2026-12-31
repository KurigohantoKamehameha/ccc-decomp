// Names of buttons in the texts of the game, such as "press the □ button"
#ifndef PORT_BUTTON_NAMES_H
#define PORT_BUTTON_NAMES_H

// The text with the names of what the player presses instead. Without a button in it, it comes back as it is; a changed one is only
// good until the next call.
const char *ButtonNames_Follow(const char *text);

#endif
