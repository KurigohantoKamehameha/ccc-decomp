#ifndef GAME_CHECKPOINT_FUNCS_H
#define GAME_CHECKPOINT_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void Checkpoint_Create(int unused);
void Checkpoint_CreateForRound(void);
void Checkpoint_Load(void);
void Checkpoint_Restore(void);
void Checkpoint_Store(void);
#ifdef __cplusplus
}
#endif

#endif
