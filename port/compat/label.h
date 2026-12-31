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
    // It goes to the lower edge of the screen, but not to a side.
    LABEL_BOTTOM,
    // The same with the upper edge.
    LABEL_TOP,
    // It goes to the nearest edge of the screen.
    LABEL_EDGE,
    // It is pulled apart from its middle, so that it surrounds the screen.
    LABEL_AROUND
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
