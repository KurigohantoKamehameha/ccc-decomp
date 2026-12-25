#ifndef GAME_RENDER_TASK_FUNCS_H
#define GAME_RENDER_TASK_FUNCS_H

typedef struct Mat4A Mat4A;
typedef struct MobLayout MobLayout;
typedef struct MobPart MobPart;
typedef struct RenderTask RenderTask;
typedef struct Script Script;

#ifdef __cplusplus
extern "C" {
#endif
void RenderTask_AnimatePos(Script *script, int i, int j, int t, int arg, int bit);
void RenderTask_AnimateRot(Script *script, int i, int j, int t, int arg, int bit);
void RenderTask_AnimateScale(Script *script, int i, int j, int to, int t, int arg, int bit);
void RenderTask_ApplyCamera(Mat4A *matrix, RenderTask *task);
void RenderTask_BuildMatrix(MobLayout *mobLayout, int i, RenderTask *renderTask, Mat4A *par);
void RenderTask_Clear(void *renderTask);
void RenderTask_Draw(MobLayout *mobLayout, RenderTask *element);
void RenderTask_DrawAll(int param_1);
int RenderTask_DrawCircle(MobLayout *mobLayout, RenderTask *task);
int RenderTask_DrawDialogMob(void *o, RenderTask *renderTask);
int RenderTask_DrawImage(MobLayout *mobLayout, RenderTask *item);
void RenderTask_DrawLayout(void *a, void *b);
int RenderTask_DrawMob(int a, RenderTask *renderTask);
int RenderTask_DrawNameIcon(MobLayout *res, RenderTask *renderTask);
int RenderTask_DrawNameText(MobLayout *mobLayout, RenderTask *renderTask);
int RenderTask_DrawPortrait(void *a0, RenderTask *info);
int RenderTask_DrawRing(MobLayout *mobLayout, RenderTask *task);
int RenderTask_DrawScreenFrame(MobLayout *mobLayout, MobPart *mobPart);
int RenderTask_DrawText(MobLayout *mobLayout, RenderTask *task);
int RenderTask_DrawText2Color(MobLayout *mobLayout, RenderTask *task);
int RenderTask_DrawType11Stub(void);
int RenderTask_DrawType12Stub(void);
int RenderTask_DrawType13Stub(void);
int RenderTask_DrawType14Stub(void);
int RenderTask_DrawType15Stub(void);
int RenderTask_DrawType16Stub(void);
int RenderTask_DrawType17Stub(void);
int RenderTask_DrawType18Stub(void);
int RenderTask_DrawType19Stub(void);
int RenderTask_DrawType20Stub(void);
int RenderTask_DrawType21Stub(void);
int RenderTask_DrawType23Stub(void);
int RenderTask_DrawType24Stub(void);
int RenderTask_GetMobId(RenderTask *task);
int RenderTask_SetScissor(MobLayout *mobLayout, RenderTask *item);
void RenderTask_StartWave(Script *script, int i, int j, int to, int t, int a, int b, int bit);
void RenderTask_UpdateAll(MobLayout *o);
#ifdef __cplusplus
}
#endif

#endif
