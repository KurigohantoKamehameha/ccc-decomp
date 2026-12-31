// Turning the camera with the right stick or the mouse, wherever the game lets the shoulder buttons turn it.
#ifndef PORT_FREE_CAMERA_H
#define PORT_FREE_CAMERA_H

struct GameCamera;

// One step of the game: turns the camera around the player. The direction is -1 when the game's own option reverses it.
void FreeCamera_Turn(GameCamera *camera, int direction);
// Moves the wanted place of the camera up or down around what it looks at.
void FreeCamera_Tilt(const GameCamera *camera, float *eye, const float *target);
// Takes most of a shake back when the player wants less of them. The places are those the shake has just made.
void FreeCamera_CalmShake(const GameCamera *camera, float *eye, float *target);

#endif
