// The gamepad shakes along with the game's camera. The PSP could not do this, but the game marks every hit and every quake
// with a shake of its own, so those also tell when and how strongly.
#ifndef PORT_VIBRATION_H
#define PORT_VIBRATION_H

struct GameCamera;

// Called for every step in which the camera shakes.
void Vibration_FollowCamera(const GameCamera *camera);

#endif
