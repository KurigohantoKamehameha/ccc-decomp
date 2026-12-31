// Names what the game draws next, so that the same thing can be found again in its next picture.
#ifndef PORT_LABEL_H
#define PORT_LABEL_H

#ifdef __cplusplus
extern "C" {
#endif

#define LABEL_NEW 1
#define LABEL_CUT 2

// A thing that is new has no earlier place. After the last shape comes a 0; without a name the likeliest one is taken.
void Label_Shapes(const void *thing, int isNew);
// The next shapes were cut by the game, so that they have other corners each time. Label_Shapes(0, 0) ends this too.
void Label_CutShapes(void);

#ifdef __cplusplus
}
#endif

#endif
