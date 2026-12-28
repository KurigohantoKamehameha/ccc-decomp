#ifndef GAME_OBJECTIVE_TIMER_GLOBALS_H
#define GAME_OBJECTIVE_TIMER_GLOBALS_H

enum ObjectiveTimerState {
    OBJECTIVE_TIMER_IDLE,
    OBJECTIVE_TIMER_RESTART,
    OBJECTIVE_TIMER_WAITING,
    OBJECTIVE_TIMER_SHOWN,
    OBJECTIVE_TIMER_COOLDOWN,
    OBJECTIVE_TIMER_FINISHED,
    OBJECTIVE_TIMER_START_BRIEF,
    OBJECTIVE_TIMER_SHOWN_BRIEFLY
};

#ifdef __cplusplus
extern "C" {
#endif
extern int g_ObjectiveTimerCount;
extern int g_ObjectiveTimerLimit;
extern int g_ObjectiveTimerState;
#ifdef __cplusplus
}
#endif

#endif
