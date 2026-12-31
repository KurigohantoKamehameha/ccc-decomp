// The game in English. All texts come from the English patch on the player's own disc image; only what its changes to the program do is
// written anew here. Source files use BY_LANGUAGE for numbers that differ.
#ifndef PORT_ENGLISH_H
#define PORT_ENGLISH_H

#include "../language.h"

#define BY_LANGUAGE(japanese, english) (Language_Get() == LANGUAGE_ENGLISH ? (english) : (japanese))

// A letter is this many points wide, and a name has up to this many of them.
#define ENGLISH_LETTER 7
#define ENGLISH_NAME 11

#ifdef __cplusplus
extern "C" {
#endif
// Texts that are too long for their old place only say where the new one is. Every other text comes back unchanged.
const char *English_Follow(const char *text);
// A text the patch added to the executable, by its address on the PSP
const char *English_GetText(unsigned int address);
// Whether the player chose the small letters above words that the patch has for a real PSP
bool English_HasSmallRuby(void);
// Points from the start of a text to its end, with a space behind it
float English_GetWidth(const char *text);
// Small letters above a word are at least this far apart.
int English_GetSmallStep(void);
// The information matrix: from one rank to the next, and how wide a picture with a part of a servant's name is. Most names have two lines.
float English_GetRankStep(int index);
float English_GetNameWidth(int servant, int part, int entry, int width);
bool English_HasNameLines(int servant);
#define ENGLISH_NAME_LINE 254.0f
#define ENGLISH_LINE_STEP 18.0f
// The profile screen: the bar behind a title, and where a question starts
float English_GetProfileOffset(int chara, int row);
float English_GetQuestionTop(const char *part, float top);
#ifdef __cplusplus
}
#endif

#endif
