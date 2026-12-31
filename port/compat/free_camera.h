// Turning the camera with the right stick or the mouse, wherever the game lets the shoulder buttons turn it.
#ifndef PORT_FREE_CAMERA_H
#define PORT_FREE_CAMERA_H

// Where the camera of a step was. The turn and the tilt are all that the hand has done to it so far, in degrees.
typedef struct CameraView {
    float eye[3], target[3];
    float turn, tilt;
    // Whether the player could turn it in that step
    int isFree;
} CameraView;

#ifdef __cplusplus
extern "C" {
#endif
void FreeCamera_GetView(CameraView *view);
// How far the hand has turned the camera at this moment, which may be between two steps
void FreeCamera_GetHand(float *turn, float *tilt);
// Turns a place around another, in degrees.
void FreeCamera_Rotate(float *place, const float *middle, float turn, float tilt);
#ifdef __cplusplus
}

struct GameCamera;

// One step of the game: turns the camera around the player. The direction is -1 when the game's own option reverses it.
void FreeCamera_Turn(GameCamera *camera, int direction);
// Moves the wanted place of the camera up or down around what it looks at.
void FreeCamera_Tilt(const GameCamera *camera, float *eye, const float *target);
// What the hand asks for in this step, in degrees
void FreeCamera_Read(float *turn, float *tilt);
// How much of a change is left when the view is already tilted by so much on top of what the player chose
float FreeCamera_LimitTilt(float tilt, float change);
// Takes most of a shake back when the player wants less of them. The places are those the shake has just made.
void FreeCamera_CalmShake(const GameCamera *camera, float *eye, float *target);
// How much further than the picture the camera has to look, because it may turn before the next step
float FreeCamera_GetRoom();
#endif

#endif
