#ifndef GAME_ROTATION_KEYS_FUNCS_H
#define GAME_ROTATION_KEYS_FUNCS_H

extern "C" {
unsigned short RotationKeys_GetMode(char *p);
float RotationKeys_GetRandomX(char *p);
float RotationKeys_GetRandomY(char *p);
float RotationKeys_GetRandomZ(char *p);
unsigned short RotationKeys_HasRandomScale(char *p);
}

#endif
