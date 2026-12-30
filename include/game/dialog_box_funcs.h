#ifndef GAME_DIALOG_BOX_FUNCS_H
#define GAME_DIALOG_BOX_FUNCS_H

typedef struct Item Item;
typedef struct MobLayout MobLayout;
typedef struct Sub1 Sub1;

#ifdef __cplusplus
extern "C" {
#endif
int DialogBox_FindTextEnd(void *script, Item *renderTask, float *x, float *y);
int DialogBox_DrawText(MobLayout *mobLayout, Sub1 *a1);
int DialogBox_GetFrameLayer(void);
int DialogBox_GetTextLayer(void);
void DialogBox_SetFrameLayer(int layer);
void DialogBox_SetOutline(int isOutlined);
void DialogBox_SetTextLayer(int layer);
#ifdef __cplusplus
}
#endif

#endif
