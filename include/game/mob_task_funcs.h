#ifndef GAME_MOB_TASK_FUNCS_H
#define GAME_MOB_TASK_FUNCS_H

struct MobLayout;
struct MobPart;

extern "C" {
int MobTask_Update(MobLayout *mobLayout, MobPart *mobPart);
}

#endif
