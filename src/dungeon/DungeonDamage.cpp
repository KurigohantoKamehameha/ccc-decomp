#include "game/dungeon_damage.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_globals.h"
#include "game/dungeon_damage_funcs.h"
#include "game/dungeon_damage_globals.h"
#include "game/game_camera.h"
#include "game/gfx_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"

extern "C" {
extern char s_dungeon_damage_dat[];
}

void DungeonDamage_Open(void)
{
    LayoutRes_Load(s_dungeon_damage_dat, 0x3F, (int)5);
    Mob_SetFrame(LayoutRes_Get(0x3F, 1), 0x19);
    DungeonDamage *damage = 0;
    DungeonDamage *memory = (DungeonDamage *)Mem_New(sizeof(DungeonDamage));
    if (memory) {
        DungeonDamage_Ctor(memory);
        damage = memory;
    }
    g_DungeonDamage = damage;
    DungeonDamage_LoadAssets(damage);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 0, 0, -1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 1, 0, -1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 2, 0, -1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 3, 0, -1);
}

struct C : Task {
    int pad48[2];

    struct E {
        int mob;
        int r[11];
    } e[5];
};

void DungeonDamage_Close(void)
{
    if (((C *)g_DungeonDamage)) {
        LayoutRes_Unload(0x3F);
        for (int i = 0; i < 5; i++)
            Mob_Delete((Mob *)((C *)g_DungeonDamage)->e[i].mob);
        TexBank_Free(0x3F);
        delete ((C *)g_DungeonDamage);
        g_DungeonDamage = 0;
    }
}

void DungeonDamage_Show(Vec3WA *p0, int p1, int p2, int p3, int p4)
{
    if (g_DungeonDamage == 0) {
        return;
    }
    DungeonDamage_Add(g_DungeonDamage, p0, p1, p2, p3, p4, p2, p3);
}

void DungeonDamage_Dtor(DungeonDamage *dungeonDamage, int f)
{
    if (dungeonDamage) {
        dungeonDamage->vtable = DungeonDamage_vtable;
        Task_Dtor((Task *)dungeonDamage, 0);
        if (f & 1)
            Mem_Free(dungeonDamage);
    }
}

DungeonDamage *DungeonDamage_Ctor(DungeonDamage *damage)
{
    Task_Ctor((Task *)damage, 0);
    damage->vtable = DungeonDamage_vtable;
    return damage;
}

void DungeonDamage_LoadAssets(DungeonDamage *dungeonDamage)
{
    int i;
    for (i = 0; i < 5; i++) {
        dungeonDamage->slots[i].flags = 0;
        dungeonDamage->slots[i].delay = 0;
        dungeonDamage->slots[i].mob = Mob_CreateOrFail(1, LayoutRes_Get(0x3F, 0), -1, 0, 0);
        *dungeonDamage->slots[i].mob->packs = 0x14;
        Mob_SetPriority(dungeonDamage->slots[i].mob->layout, 0);
    }
    Task_AddChild(g_RootTask, (Task *)dungeonDamage);
    Task_SetPriority((Task *)dungeonDamage, 7);
}

int DungeonDamage_Add(DungeonDamage *dungeonDamage, void *p1, int p2, int p3, int p4, int p5, int arg6, int arg7)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (!(dungeonDamage->slots[i].flags & DAMAGE_SLOT_USED)) {
            void *cam = &g_Camera->camera;
            struct Vec4 v;
            if (p2 < 0) {
                Mob_Play(dungeonDamage->slots[i].mob, -1, 0, 0);
            } else {
                Mob_Play(dungeonDamage->slots[i].mob, -1, 1, 0);
            }
            Camera_Project((Camera *)cam, (Vec3 *)&v, (Vec3 *)p1);
            dungeonDamage->slots[i].amount = p2;
            dungeonDamage->slots[i].x = v.x;
            dungeonDamage->slots[i].y = v.y;
            dungeonDamage->slots[i].color = p3;
            dungeonDamage->slots[i].flags = DAMAGE_SLOT_USED;
            dungeonDamage->slots[i].delay = p4;
            if (p4 == 0) {
                dungeonDamage->slots[i].flags |= DAMAGE_SLOT_STARTED;
            }
            if (p5 != 0) {
                dungeonDamage->slots[i].flags |= DAMAGE_SLOT_SECOND_DIGITS;
            }
            return 1;
        }
    }
    return 0;
}

void DungeonDamage_Update(void *oArg)
{
    DungeonDamage *object = (DungeonDamage *)oArg;
    int i;
    for (i = 0; i < 5; i++) {
        if (object->slots[i].delay) {
            object->slots[i].delay--;
            if (object->slots[i].delay != 0)
                continue;
            object->slots[i].flags |= DAMAGE_SLOT_STARTED;
        }
        if ((object->slots[i].flags & (DAMAGE_SLOT_USED | DAMAGE_SLOT_STARTED)) ==
            (DAMAGE_SLOT_USED | DAMAGE_SLOT_STARTED)) {
            if (object->slots[i].mob->flags & MOB_ENDED) {
                object->slots[i].flags = 0;
            } else {
                Mob_Update(object->slots[i].mob);
                Mob_UpdateParts((MobLayout *)object->slots[i].mob->layout, 0, 0, 0);
            }
        }
    }
}

void DungeonDamage_Draw(DungeonDamage *dungeonDamage)
{
    int t0[10] = {0x0109000C, 0x0109000D, 0x0109000E, 0x0109000F, 0x01090010, 0x01090011, 0x01090012, 0x01090013,
        0x01090014, 0x01090015};
    int t1[10] = {0x01090016, 0x01090017, 0x01090018, 0x01090019, 0x0109001A, 0x0109001B, 0x0109001C, 0x0109001D,
        0x0109001E, 0x0109001F};
    int t2[10] = {0x01090002, 0x01090003, 0x01090004, 0x01090005, 0x01090006, 0x01090007, 0x01090008, 0x01090009,
        0x0109000A, 0x0109000B};
    char buf[0x20];
    int i;
    for (i = 0; i < 5; i++) {
        int len, idx, j;
        int *tbl;
        if ((dungeonDamage->slots[i].flags & (DAMAGE_SLOT_USED | DAMAGE_SLOT_STARTED)) !=
            (DAMAGE_SLOT_USED | DAMAGE_SLOT_STARTED))
            continue;
        len = sprintf(buf, "%d", abs(dungeonDamage->slots[i].amount));
        if (dungeonDamage->slots[i].amount < 0) {
            tbl = t2;
        } else if (dungeonDamage->slots[i].flags & DAMAGE_SLOT_SECOND_DIGITS) {
            tbl = t1;
        } else {
            tbl = t0;
        }
        if (len > 4)
            len = 4;
        j = 0;
        for (idx = 4 - len; idx < 4; idx++) {
            MobPart *part = &(((MobLayout *)dungeonDamage->slots[i].mob->layout)->parts)[idx];
            float x = dungeonDamage->slots[i].x + part->mtx[12] + 16.0f;
            float y = dungeonDamage->slots[i].y + part->mtx[13] + 16.0f - 32.0f;
            unsigned int col = (part->color.rgba[3] << 24) | (((dungeonDamage->slots[i].color >> 16) & 0xFF) << 16) |
                               (((dungeonDamage->slots[i].color >> 8) & 0xFF) << 8) |
                               (dungeonDamage->slots[i].color & 0xFF);
            Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, col, 0, 0, tbl[buf[j] - '0'], 0, part->priority);
            j++;
        }
    }
}
