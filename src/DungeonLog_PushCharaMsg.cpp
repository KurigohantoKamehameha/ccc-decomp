#include "game/cha_data_funcs.h"
#include "game/chunk_funcs.h"
#include "game/dungeon_log_funcs.h"
#include "game/libc_funcs.h"
#include "game/skill_funcs.h"

extern "C" {
typedef struct Log {
    char p0[0x164];
    char chunk[0x15F0 - 0x164];
    char msg[32][0x81];
    int ids[32];
    int f2690;
    int head;
    int f2698;
    int count;
} Log;

extern char D_089BBD50[];

void DungeonLog_PushCharaMsg(void *lArg, int id, int arg2)
{
    Log *l = (Log *)lArg;
    sprintf(l->msg[l->head], D_089BBD50, ChaData_Text0(id), Chunk_Find((int *)l->chunk, 0));
    l->ids[l->head] = Skill_GetIcon(id);
    l->head++;
    l->count++;
    l->head &= 0x1F;
}
}
