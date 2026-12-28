#ifndef GAME_RENDER_QUEUE_FUNCS_H
#define GAME_RENDER_QUEUE_FUNCS_H

typedef struct MtxCmd MtxCmd;

#ifdef __cplusplus
extern "C" {
#endif
void RenderQueue_Flush(void);
void RenderQueue_Init(void);
void RenderQueue_Run(int *cmd);
MtxCmd *RenderQueue_RunMatrix(MtxCmd *cmd);
int *RenderQueue_RunTexMapMode(int *cmd);
int *RenderQueue_RunTexProjMapMode(int *cmd);
void RenderQueue_Select(int which);
#ifdef __cplusplus
}
#endif

#endif
