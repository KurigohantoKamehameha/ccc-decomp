#ifndef GAME_LOGO_GLOBALS_H
#define GAME_LOGO_GLOBALS_H

typedef struct Logo Logo;

#ifdef __cplusplus
extern "C" {
#endif
extern Logo *g_Logo;
extern int g_LogoImages[5];
extern char Logo_vtable[];
#ifdef __cplusplus
}
#endif

#endif
