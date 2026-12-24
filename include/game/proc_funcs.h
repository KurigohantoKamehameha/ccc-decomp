#ifndef GAME_PROC_FUNCS_H
#define GAME_PROC_FUNCS_H

extern "C" {
void Proc_Render3D(void);
void Proc_UpdateAnimations(void);
void Proc_UpdateCollisions(void);
void Proc_UpdateInput(void);
void Proc_UpdatePositions(void);
}

#endif
