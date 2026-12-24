#ifndef GAME_CHECKPOINT_FUNCS_H
#define GAME_CHECKPOINT_FUNCS_H

extern "C" {
void Checkpoint_Create(int arg0);
void Checkpoint_CreateForRound(void);
void Checkpoint_Load(void);
void Checkpoint_Restore(void);
void Checkpoint_Store(void);
}

#endif
