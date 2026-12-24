#ifndef GAME_MOB_TASK_FUNCS_H
#define GAME_MOB_TASK_FUNCS_H

typedef struct MobLayout MobLayout;
typedef struct MobPart MobPart;

#ifdef __cplusplus
extern "C" {
#endif
int MobTask_Update(MobLayout *mobLayout, MobPart *mobPart);
#ifdef __cplusplus
}
#endif

#endif
