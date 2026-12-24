#ifndef GAME_IF_MODEL_GLOBALS_H
#define GAME_IF_MODEL_GLOBALS_H

typedef struct IfModel IfModel;

#ifdef __cplusplus
extern "C" {
#endif
extern IfModel *g_IfModel;
extern char *g_IfModelNames[];
extern char IfModel_vtable[];
#ifdef __cplusplus
}
#endif

#endif
