#ifndef GAME_PROC_FUNCS_H
#define GAME_PROC_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void Proc_Render3D(void);
void Proc_UpdateAnimations(void);
void Proc_UpdateCollisions(void);
void Proc_UpdateInput(void);
void Proc_UpdatePositions(void);
#ifdef __cplusplus
}
#endif

#endif
