#ifndef GAME_TEXT_TASK_FUNCS_H
#define GAME_TEXT_TASK_FUNCS_H

typedef struct MobLayout MobLayout;
typedef struct RenderTask RenderTask;

#ifdef __cplusplus
extern "C" {
#endif
int TextTask_GetPos(RenderTask *renderTask);
void TextTask_SetAlign(RenderTask *renderTask, int p1);
void TextTask_SetCharDelay(RenderTask *renderTask, int p1);
void TextTask_SetFadeSpan(RenderTask *renderTask, int p1);
void TextTask_SetPos(RenderTask *renderTask, int p1);
void TextTask_SetSize(RenderTask *renderTask, int a, int height);
void TextTask_SetWrap(RenderTask *renderTask, int p1);
int TextTask_Update(MobLayout *mobLayout, RenderTask *renderTask);
#ifdef __cplusplus
}
#endif

#endif
