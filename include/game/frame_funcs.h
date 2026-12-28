#ifndef GAME_FRAME_FUNCS_H
#define GAME_FRAME_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void Frame_Begin(void);
void Frame_End(void);
void Frame_Run(void);
void Frame_SetEffectsBeforeUi(unsigned char enabled);
#ifdef __cplusplus
}
#endif

#endif
