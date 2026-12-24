#ifndef GAME_POEM_GLOBALS_H
#define GAME_POEM_GLOBALS_H

typedef struct Poem Poem;
typedef struct PoemTask PoemTask;

#ifdef __cplusplus
extern "C" {
#endif
extern PoemTask *g_Poem;
extern Poem *g_PoemCurrent;
extern int g_PoemPos;
extern char D_089BD460;
extern char D_089BD554[];
extern char D_089BD56C[];
extern char Poem_ifaceVtable[];
#ifdef __cplusplus
}
#endif

#endif
