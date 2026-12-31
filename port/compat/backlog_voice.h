#include "game/addr.h"

// Hearing the voices of earlier lines again in the backlog. Left and right choose a line, the circle button plays it.
#ifndef PORT_BACKLOG_VOICE_H
#define PORT_BACKLOG_VOICE_H

#ifdef __cplusplus
extern "C" {
#endif

// A voice belongs to the line that comes right after it.
void BacklogVoice_NoteVoice(int channel, Addr voice);
void BacklogVoice_NoteLine(const char *text);
// Around the drawing of all lines. Lines are drawn from the newest to the oldest.
void BacklogVoice_StartLines(void);
unsigned int BacklogVoice_DrawLine(const char *text, float y, int height, unsigned int color);
void BacklogVoice_Update(void);
void BacklogVoice_Stop(void);

#ifdef __cplusplus
}
#endif

#endif
