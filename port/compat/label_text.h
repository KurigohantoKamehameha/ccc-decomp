// Upright letters like those of the labels in the English patch, for the settings of the port. The game's own font is slanted.
#ifndef PORT_LABEL_TEXT_H
#define PORT_LABEL_TEXT_H

struct Layout;

enum LabelSize {
    LABEL_NORMAL,
    LABEL_SMALL,
    LABEL_TITLE,
    LABEL_SIZE_COUNT
};

// Whether it has this character. There are capitals, digits and signs only.
bool LabelText_Has(char letter);
float LabelText_GetAdvance(LabelSize size, char letter);
// The text begins at x, and its capitals have their middle at y. Returns where it ends.
float LabelText_Draw(Layout *layout, float x, float y, LabelSize size, unsigned int color, const char *text, int count, float part, int priority);
// Whether these pixels are the letters
bool LabelText_Owns(const void *pixels);

#endif
