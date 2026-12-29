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
extern int D_089BBC60;
}

void DungeonDamage_Open(void)
{
    int temp_v0;
    int var_s1;

    LayoutRes_Load((const char *)&D_089BBC60, 0x3F, (void *)(5));
    Mob_SetFrame(LayoutRes_Get(0x3F, 1), 0x19);
    var_s1 = 0;
    temp_v0 = (int)(Mem_New(0x140));
    if (temp_v0 != 0) {
        DungeonDamage_Ctor((void *)temp_v0);
        var_s1 = temp_v0;
    }
    g_DungeonDamage = (DungeonDamage *)var_s1;
    DungeonDamage_LoadAssets((DungeonDamage *)var_s1);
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
    DungeonDamage_Add((DungeonDamage *)g_DungeonDamage, p0, p1, p2, p3, p4, p2, p3);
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

void *DungeonDamage_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = (int *)&DungeonDamage_vtable;
    return arg0;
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
    Task_AddChild((Task *)g_RootTask, (Task *)dungeonDamage);
    Task_SetPriority((Task *)dungeonDamage, 7);
}

int DungeonDamage_Add(DungeonDamage *dungeonDamage, void *p1, int p2, int p3, int p4, int p5, int arg6, int arg7)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (!(dungeonDamage->slots[i].flags & 1)) {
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
            dungeonDamage->slots[i].flags = 1;
            dungeonDamage->slots[i].delay = p4;
            if (p4 == 0) {
                dungeonDamage->slots[i].flags |= 2;
            }
            if (p5 != 0) {
                dungeonDamage->slots[i].flags |= 4;
            }
            return 1;
        }
    }
    return 0;
}

struct Obj {
    char pad[0x50];
    struct DungeonDamageSlot slots[5];
};

void DungeonDamage_Update(void *oArg)
{
    Obj *object = (Obj *)oArg;
    int i;
    for (i = 0; i < 5; i++) {
        if (object->slots[i].delay) {
            object->slots[i].delay--;
            if (object->slots[i].delay != 0)
                continue;
            object->slots[i].flags |= 2;
        }
        if ((object->slots[i].flags & 3) == 3) {
            if (object->slots[i].mob->flags & 2) {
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
        if ((dungeonDamage->slots[i].flags & 3) != 3)
            continue;
        len = sprintf(buf, "%d", abs(dungeonDamage->slots[i].amount));
        if (dungeonDamage->slots[i].amount < 0) {
            tbl = t2;
        } else if (dungeonDamage->slots[i].flags & 4) {
            tbl = t1;
        } else {
            tbl = t0;
        }
        if (len > 4)
            len = 4;
        j = 0;
        for (idx = 4 - len; idx < 4; idx++) {
            MobPart *part = &((MobPart *)((MobLayout *)dungeonDamage->slots[i].mob->layout)->parts)[idx];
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
