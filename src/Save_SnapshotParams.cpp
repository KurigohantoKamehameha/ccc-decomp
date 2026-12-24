#include "game/libc_funcs.h"
#include "game/save_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/save_globals.h"
#include "game/save.h"

extern "C" {
extern int g_SnapshotMasterParams;
extern int g_SnapshotAbilities;
extern int g_SnapshotSkills;

void Save_SnapshotParams(void)
{
    *((int *)(((signed char *)(((char *)&g_Save))) + 0xE9C)) = 0;
    memcpy(&g_SnapshotMasterParams, (((char *)&g_Save)) + 0xCC4, 0x16);
    memcpy(&g_SnapshotServantParam, (((char *)&g_Save)) + 0xEB0, 0x6C);
    memcpy(&g_SnapshotAbilities, (((char *)&g_Save)) + 0xB0, 0x14);
    if (1) {
        ServantSkill_List(&g_SnapshotSkills, 0);
    }
}
}
