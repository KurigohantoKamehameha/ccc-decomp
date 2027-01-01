// Names what the game draws next, so that the same thing can be found again in its next picture.
#ifndef PORT_LABEL_H
#define PORT_LABEL_H

#ifdef __cplusplus
extern "C" {
#endif

#define LABEL_NEW 1
#define LABEL_CUT 2

// What a picture of another shape than the PSP's does with a 2D shape
typedef enum LabelPlace {
    // It stays in the middle.
    LABEL_MIDDLE,
    // The same, for the parts of the interface that can be hidden like those at the edges.
    LABEL_DISPLAY,
    // It stays there too, but if it fills the PSP's screen it is a page, and the sides get a frame.
    LABEL_PICTURE,
    // The same for a movie. The frame gets dark with it.
    LABEL_MOVIE,
    // The dialogue at the lower edge of the screen: portraits go to their side, and the window reaches from one to the other.
    LABEL_BOTTOM,
    // Its text begins at the left.
    LABEL_BOTTOM_LEFT,
    // Narration, at the left of the upper edge
    LABEL_TOP,
    // It goes to the nearest edge of the screen.
    LABEL_EDGE,
    // It goes to the right one, however long it is.
    LABEL_RIGHT,
    // It is pulled apart from its middle, so that it surrounds the screen.
    LABEL_AROUND,
    // The display of a battle: the health at the top, the commands at the bottom, and each at its own side
    LABEL_SIDES,
    // A page of the menu: its background and its bars reach the edges, and the rest goes to the left or to the right one.
    LABEL_MENU,
    // One with a list, whose tabs and last column are at the right end of the rows
    LABEL_MENU_LIST,
    // The same with only the numbers at the right, because above the list are values that belong together
    LABEL_MENU_NUMBERS,
    // One with names at the left and their values in the middle of the room beside them
    LABEL_MENU_VALUES,
    // Something in a page that stays together in the middle
    LABEL_MENU_MIDDLE,
    // One with a box in the middle
    LABEL_MENU_BOX,
    // It fills the picture by itself.
    LABEL_WHOLE
} LabelPlace;

// A thing that is new has no earlier place. After the last shape comes a 0; without a name the likeliest one is taken.
void Label_Shapes(const void *thing, int isNew);
// The next shapes were cut by the game, so that they have other corners each time. Label_Shapes(0, 0) ends this too.
void Label_CutShapes(void);
// The next shapes are one thing, up to the next call.
void Label_Place(LabelPlace place);

#ifdef __cplusplus
}
#endif

#endif
