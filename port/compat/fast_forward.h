// Fast-forward: where it is possible, and what the screen shows meanwhile
#ifndef PORT_FAST_FORWARD_H
#define PORT_FAST_FORWARD_H

#ifdef __cplusplus
extern "C" {
#endif

#define FAST_FORWARD_SPEED 2

// Scenes of the story and battles
int FastForward_IsPossible(void);
// Called at the end of every picture the game draws
void FastForward_Draw(void);

#ifdef __cplusplus
}
#endif

#endif
