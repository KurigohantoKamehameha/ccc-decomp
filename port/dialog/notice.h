// Short messages of the port in the corner of the picture, and the frame counter.
#ifndef PORT_NOTICE_H
#define PORT_NOTICE_H

#include "../language.h"

#ifdef __cplusplus
extern "C" {
#endif

// The texts, one for each language, have to stay where they are. 0 takes the last one away.
void Notice_Show(const char *const text[LANGUAGE_COUNT]);
// Called for every picture the game makes, after everything else was drawn.
void Notice_Draw(void);

#ifdef __cplusplus
}
#endif

#endif
