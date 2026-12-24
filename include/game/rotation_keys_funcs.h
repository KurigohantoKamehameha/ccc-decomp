#ifndef GAME_ROTATION_KEYS_FUNCS_H
#define GAME_ROTATION_KEYS_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
unsigned short RotationKeys_GetMode(char *p);
float RotationKeys_GetRandomX(char *p);
float RotationKeys_GetRandomY(char *p);
float RotationKeys_GetRandomZ(char *p);
unsigned short RotationKeys_HasRandomScale(char *p);
#ifdef __cplusplus
}
#endif

#endif
