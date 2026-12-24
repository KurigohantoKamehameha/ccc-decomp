#ifndef GAME_FORCE_KEYS_FUNCS_H
#define GAME_FORCE_KEYS_FUNCS_H

extern "C" {
unsigned short ForceKeys_GetKind(char *p);
float ForceKeys_GetRandom(char *p);
unsigned short ForceKeys_IsAccelerating(char *p);
}

#endif
