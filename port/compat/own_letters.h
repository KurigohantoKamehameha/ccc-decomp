#ifndef PORT_OWN_LETTERS_H
#define PORT_OWN_LETTERS_H

#ifdef __cplusplus
extern "C" {
#endif
// Whether these pixels are letters in one of the fonts of the English patch. Texture packs have others, which do not go with the rest.
int English_HasOwnLetters(const void *pixels);
#ifdef __cplusplus
}
#endif

#endif
