#ifndef GAME_COLOR_KEYS_FUNCS_H
#define GAME_COLOR_KEYS_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
unsigned short ColorKeys_GetBlend(void *keys);
float ColorKeys_GetRandomA(void *keys);
float ColorKeys_GetRandomB(char *keys);
float ColorKeys_GetRandomG(void *keys);
float ColorKeys_GetRandomR(char *keys);
#ifdef __cplusplus
}
#endif

#endif
