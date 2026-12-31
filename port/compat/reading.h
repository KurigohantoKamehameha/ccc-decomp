// Auto mode: turns the pages of dialogues and narrations by itself. Fast-forward does the same, without waiting for voices.
#ifndef PORT_READING_H
#define PORT_READING_H

#ifdef __cplusplus
extern "C" {
#endif

void Reading_StartText(const char *text);
void Reading_EndText(void);
// Whether a script that asks for this button should be told that it was pressed.
bool Reading_IsPressed(int button);
// Called for every step, to switch it on and off.
void Reading_Update(void);

#ifdef __cplusplus
}
#endif

#endif
