// The echo of the sound mixer.
#ifndef PORT_ECHO_H
#define PORT_ECHO_H

void Echo_Reset(void);
// Puts in one stereo sample at 44100 Hz and gives back the echo of what came before.
void Echo_Run(int left, int right, int out[2]);

#endif
