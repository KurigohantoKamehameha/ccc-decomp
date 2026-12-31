#ifndef GAME_SCRIPT_TASK_H
#define GAME_SCRIPT_TASK_H

#include "game/ref.h"
#include "game/list_node.h"
#include "game/script_state.h"

enum { SCRIPT_TASK_MAX_ID = 0x100 };

typedef struct ScriptTaskLink {
    ListLink link;
    REF(struct ScriptTask) task;
    char padC[0x4];
} ScriptTaskLink;

typedef struct ScriptTask {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int id;
    char pad4C[0x4];
    Script script;
    ScriptTaskLink node;
} ScriptTask;

#endif
