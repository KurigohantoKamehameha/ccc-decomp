// Names stay in the save when the language changes, and the Japanese font has no simplified Chinese. The Chinese one has all Japanese
// letters in the same places and its own behind them, so when it is installed the other languages get those pages too.
#ifndef PORT_LETTERS_H
#define PORT_LETTERS_H

#include <stdint.h>

// Whether this pack has the font, and letters are missing in it
int Letters_AreMissing(const char *pack);
// Returns the file with the letters added, which the caller frees, or 0 when it is another file or cannot have them.
uint8_t *Letters_Add(const char *name, const uint8_t *data, int size, int *newSize);

#endif
