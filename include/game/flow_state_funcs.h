#ifndef GAME_FLOW_STATE_FUNCS_H
#define GAME_FLOW_STATE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void FlowState_CloseDefault(void);
void FlowState_Dtor(void *state, int flags);
int FlowState_OpenDefault(void);
int FlowState_ReturnFalse(void);
int FlowState_UpdateCloseDefault(void);
int FlowState_UpdateOpenDefault(void);
#ifdef __cplusplus
}
#endif

#endif
