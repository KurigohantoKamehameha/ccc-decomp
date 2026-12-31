// The port writes its texts in UTF-8; the game draws them with the codes of its own font.
#ifndef PORT_GAME_TEXT_H
#define PORT_GAME_TEXT_H

// Characters the font does not have are left out.
void GameText_Convert(const char *from, char *to, int size);

#endif
