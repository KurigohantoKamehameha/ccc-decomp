#include "game/dungeon_hud.h"
#include "game/actor_funcs.h"
#include "game/area_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/chara_globals.h"
#include "game/chara_ids.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_hud_globals.h"
#include "game/dungeon_log_funcs.h"
#include "game/event_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/game_flags.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/minimap_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pad.h"
#include "game/panel_surface.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/surface_funcs.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern char D_089BBC88[1];
extern char D_089BBCA4[1];
extern char D_089BBCC4[1];
extern char D_089BBCE4[1];
extern char D_089BBD08[1];
extern char D_089BBD2C[1];
void __vec_new(void *, int, int, void (*)(void *));
extern void __vec_delete(void *, int, int, void *, int, int);
extern int Number_CountDigits(int);
extern const char *D_08A2940C;
extern const char *D_08A29410;
extern const int D_089BBD58[10];
extern void Number_DrawEx(const int *, const Pos2 *, const Pos2 *, int, int, int, int, int, int, int, int);
extern char D_089BBD98[1];
extern char D_089BBE24[1];
}

void DungeonHud_Open(void)
{
    void *layout;
    void *hud;
    void *memory;
    float position[4];

    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;

    TexBank_Load(D_089BBC88, 0x19, 0);
    TexBank_Load(D_089BBCA4, 0x1C, 0);
    TexBank_Load(D_089BBCC4, 0x116, 0);
    LayoutRes_Load(D_089BBCE4, 0x29, (void *)1);
    LayoutRes_Load(D_089BBD08, 0x2A, (void *)1);
    ResTable_Add(D_089BBD2C, 0x14);

    layout = (void *)LayoutRes_Get(0x29, 1);
    Mob_MoveRootParts((Script *)layout, (const Vec3A *)position);
    layout = (void *)LayoutRes_Get(0x29, 1);
    Mob_SetFrame((Script *)layout, 0x19);
    layout = (void *)LayoutRes_Get(0x29, 1);
    Mob_SetPriority((Script *)layout, 6);

    layout = (void *)LayoutRes_Get(0x2A, 1);
    Mob_MoveRootParts((Script *)layout, (const Vec3A *)position);
    layout = (void *)LayoutRes_Get(0x2A, 1);
    Mob_SetFrame((Script *)layout, 0x19);
    layout = (void *)LayoutRes_Get(0x2A, 1);
    Mob_SetPriority((Script *)layout, 5);

    hud = 0;
    memory = Mem_New(0x2740);
    if (memory != 0) {
        DungeonHud_Ctor(memory);
        hud = memory;
    }
    g_DungeonHud = (DungeonHud *)hud;
    DungeonHud_SetupLayout(hud);
}

struct C : Task {
    int statusMob;
    int logMob;

    struct E {
        int pad[2];
        int pad8;
        int r[9];
    } e[5];
};

void DungeonHud_Close(void)
{
    if (((C *)g_DungeonHud)) {
        LayoutRes_Unload(0x29);
        LayoutRes_Unload(0x2A);
        TexBank_Free(0x19);
        TexBank_Free(0x1C);
        TexBank_Free(0x116);
        ResTable_Remove(0x14);
        Mob_Delete((Mob *)((C *)g_DungeonHud)->statusMob);
        Mob_Delete((Mob *)((C *)g_DungeonHud)->logMob);
        delete ((C *)g_DungeonHud);
        g_DungeonHud = 0;
    }
}

void DungeonHud_Show(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags | 0x1);
    return;
}

void DungeonHud_Hide(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags & -2);
    return;
}

struct S2;
struct S3;
struct S4;

struct S2 {
    char pad0[0x4];
    S3 *layout;
};

struct S3 {
    char pad0[0x88];
    S4 *parts;
};

struct S4 {
    char pad0[0x14A0];
    int mapPartFlags;
};

void DungeonHud_HideMap(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags | 0x2);
    if ((g_DungeonHud->flags & 0x8) != 0) {
        return;
    }
    ((S2 *)g_DungeonHud->statusMob)->layout->parts->mapPartFlags =
        (((S2 *)g_DungeonHud->statusMob)->layout->parts->mapPartFlags | 0x4);
    return;
}

void DungeonHud_ShowMap(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags & -3);
    if ((g_DungeonHud->flags & 0x8) != 0) {
        return;
    }
    ((S2 *)g_DungeonHud->statusMob)->layout->parts->mapPartFlags =
        (((S2 *)g_DungeonHud->statusMob)->layout->parts->mapPartFlags & -5);
    return;
}

void DungeonHud_ShowStatus(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags & -5);
    return;
}

void DungeonHud_HideStatus(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags | 0x4);
    return;
}

void DungeonHud_LoadMinimap(void)
{
    if ((*(int *)&g_DungeonHud) == 0) {
        return;
    }
    Minimap_Load((MinimapMarks *)((*(int *)&g_DungeonHud) + 336));
    return;
}

void DungeonHud_ShowCounters(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->visible = 0x1;
    return;
}

void DungeonHud_HideCounters(void)
{
    if (g_DungeonHud != 0) {
        g_DungeonHud->visible = 0;
        return;
    }
    return;
}

void DungeonHud_SetEnemyFlag(int a, unsigned char b)
{
    if (g_DungeonHud)
        DungeonHud_SetMinimapEnemyFlag((DungeonHud *)g_DungeonHud, a, b);
}

void DungeonHud_ClearAllMessages(void)
{
    if (g_DungeonHud) {
        DungeonLog_Clear((DungeonHud *)g_DungeonHud);
        DungeonHud_ClearMessages(g_DungeonHud);
        Sound_StopVoice((Sound *)g_Sound, 1, 0);
    }
}

void DungeonHud_ClearLog(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_Clear((DungeonHud *)g_DungeonHud);
    Sound_StopVoice((Sound *)g_Sound, 0x1, 0);
    return;
}

void DungeonHud_PlayMotion2(void)
{
    if ((*(int *)&g_DungeonHud) != 0) {
        Mob_Play((Mob *)(*(unsigned int *)((*(int *)&g_DungeonHud) + 0x48)), 0xffffffff, 2, 0);
        Task_SetEnabled((Task *)(*(int *)&g_DungeonHud), 1);
    }
    return;
}

void DungeonHud_PlayMotion3(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Mob_Play((Mob *)g_DungeonHud->statusMob, -1, 0x3, 0);
    return;
}

void DungeonHud_Enable(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Task_SetEnabled((Task *)g_DungeonHud, 0x1);
    return;
}

void DungeonHud_Disable(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Task_SetEnabled((Task *)g_DungeonHud, 0);
    return;
}

void DungeonHud_PushLog(int p0, int p1, int p2, int p3, int p4)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_Push((DungeonHud *)g_DungeonHud, p0, (const char *)p1, p2, p3, p4, p2, p3);
    return;
}

void DungeonHud_PushCharaMsg(int p0)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_PushCharaMsg((void *)g_DungeonHud, p0, p0);
    return;
}

int DungeonHud_IsTalking(void)
{
    if (!(g_DungeonHud == 0)) {
        if (!(g_DungeonHud->lineVisible == 0)) {
            return 0x1;
        }
        return g_DungeonHud->logCount;
    }
    return 0;
}

void DungeonHud_DrawNumberAt(float param_1, Vec4 *param_2, unsigned int param_3, unsigned int param_4, int param_5,
    unsigned int param_6, void *param_7, int param_8)
{
    if (g_DungeonHud != 0) {
        DungeonHud_DrawWorldNumber((int)g_DungeonHud, (Vec3WA *)((float *)param_2), param_3, param_4, param_5, param_6,
            (int)param_7, param_8, param_1);
    }
    return;
}

struct Obj {
    char pad0[0x44];
    void *vptr;
    char pad48[8];
    int f50;
    char pad54[0xC];
    Surface items[3];
    int minimapFlags[3];
    int flags;
    int pad160;
    char file[0xC];
    char logText[0x1020];
    char logSpeakers[0x80];
    char logFaces[0x80];
    char pad1290[0x80];
    char logVoices[0x80];
    int logWrite;
    int logLineTime;
    int logCount;
    int lineTime;
    int lineTimer;
    int lineVisible;
    int lineSpeaker;
    int lineFace;
    int lineIndex;
    int lineCount;
    int lineVoice;
    char lines[0x102];
    char pad14BE[2];
    char messagePopup[0x130];
    char message[0x1020];
    char messageIds[0x80];
    int currentMessageId;
    int messageWrite;
    int messageTimer;
    int messageCount;
    int messageTime;
    int state;
    int f26A8;
    int messageSide;
    char currentMessage[0x81];
    char pad2731[3];
    int f2734;
    bool visible;
};

void *DungeonHud_Ctor(void *o)
{
    unsigned int i;
    Task_Ctor((Task *)((Obj *)o), 0);
    ((Obj *)o)->vptr = DungeonHud_vtable;
    __vec_new(((Obj *)o)->items, 3, 0x50, (void (*)(void *))Surface_Ctor);
    FileBuf_Ctor((FileRef *)(((Obj *)o)->file));
    PopupDialog_CtorEx((PopupDialog *)(((Obj *)o)->messagePopup), 0, 1);
    memset(((Obj *)o)->minimapFlags, 0, 0xC);
    ((Obj *)o)->f50 = 0;
    memset(((Obj *)o)->logText, -1, 0x1020);
    memset(((Obj *)o)->logSpeakers, -1, 0x80);
    memset(((Obj *)o)->logFaces, 0, 0x80);
    memset(((Obj *)o)->lines, 0, 0x102);
    memset(((Obj *)o)->logVoices, -1, 0x80);
    ((Obj *)o)->flags = 0;
    ((Obj *)o)->logWrite = 0;
    ((Obj *)o)->logLineTime = 0;
    ((Obj *)o)->lineVisible = 0;
    ((Obj *)o)->logCount = 0;
    ((Obj *)o)->lineSpeaker = 0;
    ((Obj *)o)->lineFace = 0;
    ((Obj *)o)->lineIndex = 0;
    ((Obj *)o)->lineCount = 0;
    ((Obj *)o)->lineTime = -1;
    ((Obj *)o)->lineTimer = -1;
    ((Obj *)o)->f2734 = -1;
    memset(((Obj *)o)->message, 0, 0x1020);
    memset(((Obj *)o)->messageIds, -1, 0x80);
    memset(((Obj *)o)->currentMessage, 0, 0x81);
    ((Obj *)o)->currentMessageId = -1;
    ((Obj *)o)->messageWrite = 0;
    ((Obj *)o)->messageTimer = 0;
    ((Obj *)o)->state = 0;
    ((Obj *)o)->messageCount = 0;
    ((Obj *)o)->f26A8 = 0;
    ((Obj *)o)->messageSide = 0;
    ((Obj *)o)->visible = true;
    for (i = 0; i < 3; i++) {
        Surface *it = &((Obj *)o)->items[i];
        Vec2W p;
        p.x = 0.0f;
        p.y = 0.0f;
        (*(Vec2W *)&it->pos) = p;
        it->priority = 6;
        Surface_SetResource(it, 0x100014);
        it->enabled = 1;
    }
    return ((Obj *)o);
}

void DungeonHud_Dtor(DungeonHud *dungeonHud, int f)
{
    if (dungeonHud) {
        dungeonHud->vtable = (void *)DungeonHud_vtable;
        FileBuf_Release((FileBuffer *)((char *)dungeonHud + 0x164));
        Minimap_Release((MinimapMarks *)((char *)dungeonHud + 0x150));
        PopupDialog_Dtor((PopupDialog *)((char *)dungeonHud + 0x14C0), 2);
        FileBuf_Dtor((int)((char *)dungeonHud + 0x164), 2);
        __vec_delete(((char *)dungeonHud + 0x60), 3, 0x50, Surface_Dtor, 0, 0);
        Task_Dtor((Task *)dungeonHud, 0);
        if (f & 1)
            Mem_Free(dungeonHud);
    }
}

struct UpdateModel {
    int f0;
    int handle;
};

struct MapData {
    char pad0[0x14A0];
    unsigned int flags;
};

struct Map {
    char pad0[0x88];
    MapData *data;
};

struct Holder {
    int f0;
    Map *map;
};

static inline bool Pad_NoPress()
{
    return g_Pad.btn[0].pressed == 0;
}

void DungeonHud_Update(DungeonHud *dungeonHud)
{
    if ((g_GameState.flags & GAME_FIELD_ACTIVE) == 0)
        return;
    if ((dungeonHud->flags & 1) == 0 || (dungeonHud->flags & 0x20) != 0)
        return;
    if (g_GameState.pauseMode == 0) {
        if (!Event_IsActive() && Pad_NoPress()) {
            dungeonHud->flags ^= 8;
            ((Holder *)((UpdateModel *)g_DungeonHud->statusMob))->map->data->flags ^= 4;
        }
        Mob_Update((Mob *)((UpdateModel *)dungeonHud->logMob));
        DungeonLog_Update(dungeonHud);
        DungeonHud_UpdateMessage(dungeonHud);
    }
    if ((dungeonHud->flags & 4) == 0) {
        Mob_Update((Mob *)((UpdateModel *)dungeonHud->statusMob));
        DungeonHud_UpdateGauges(dungeonHud);
        Mob_UpdateParts((MobLayout *)(((UpdateModel *)dungeonHud->statusMob)->handle), 0, 0, 0);
    }
    Mob_UpdateParts((MobLayout *)(((UpdateModel *)dungeonHud->logMob)->handle), 0, 0, 0);
}

int DungeonHud_PopMessage(DungeonHud *dungeonHud)
{
    int k;
    if (dungeonHud->messageCount == 0)
        return 0;
    k = (dungeonHud->messageWrite - dungeonHud->messageCount) & 0x1F;
    strcpy(dungeonHud->currentMessage, dungeonHud->message[k]);
    dungeonHud->currentMessageId = dungeonHud->messageIds[k];
    dungeonHud->messageSide = (dungeonHud->messageSide + 1) & 1;
    dungeonHud->messageTime = 90;
    dungeonHud->messageCount--;
    return 1;
}

void DungeonHud_UpdateMessage(DungeonHud *dungeonHud)
{
    int t;
    switch (dungeonHud->state) {
    case 0:
        if (!DungeonHud_PopMessage(dungeonHud))
            break;
        PopupDialog_SetText((PopupDialog *)dungeonHud->messagePopup, dungeonHud->currentMessage, 0);
        dungeonHud->shownMessageId = dungeonHud->currentMessageId;
        dungeonHud->state++;
        dungeonHud->messageTimer = 0;
    case 1:
        t = dungeonHud->messageTimer;
        if ((t >= 0x1F && dungeonHud->messageCount) || dungeonHud->messageTime < t) {
            PopupDialog_SetState((PopupDialog *)dungeonHud->messagePopup, 3);
            dungeonHud->state++;
        } else {
            dungeonHud->messageTimer = t + 1;
            break;
        }
    case 2:
        if (!PopupDialog_IsOpen((PopupDialog *)dungeonHud->messagePopup)) {
            dungeonHud->state = 0;
            dungeonHud->messageSide = 0;
        }
        break;
    }
    if (dungeonHud->state)
        PopupDialog_Update((SvtSelect *)dungeonHud->messagePopup);
}

void DungeonHud_ClearMessages(void *arg0)
{
    (*(int *)((char *)arg0 + 0x2694)) = 0;
    (*(int *)((char *)arg0 + 0x2698)) = 0;
    (*(int *)((char *)arg0 + 0x26A4)) = 0;
    (*(int *)((char *)arg0 + 0x269C)) = 0;
    (*(int *)((char *)arg0 + 0x26A8)) = 0;
    (*(int *)((char *)arg0 + 0x26AC)) = 0;
    (*(int *)((char *)arg0 + 0x2690)) = -1;
    PopupDialog_Close((PopupDialog *)(void *)((signed char *)arg0 + 0x14C0));
}

void DungeonHud_DrawMessage(DungeonHud *dungeonHud)
{
    if ((g_GameState.flags & GAME_FIELD_ACTIVE) && ((*(int *)((char *)dungeonHud + 0x26A4)) != 0) &&
        (Event_IsActive() == 0)) {
        PopupDialog_Draw((PopupDialog *)(void *)((signed char *)dungeonHud + 0x14C0));
    }
}

void DungeonHud_SetMinimapEnemyFlag(DungeonHud *dungeonHud, int a, unsigned char b)
{
    Minimap_SetEnemyFlag((int)&dungeonHud->minimapFlags, a, b);
}

void DungeonHud_DrawOverlay(DungeonHud *dungeonHud)
{
    char *a = (char *)Actor_FindByKind(0);
    if (a) {
        TexColorVertex v[4];
        memset(v, 0, sizeof(v));
        v[0].x = 0.0f;
        v[0].y = 0.0f;
        v[0].z = 0.0f;
        v[1].x = 480.0f;
        v[1].y = 0.0f;
        v[1].z = 0.0f;
        v[2].x = 0.0f;
        v[2].y = 272.0f;
        v[2].z = 0.0f;
        v[3].x = 480.0f;
        v[3].y = 272.0f;
        v[3].z = 0.0f;
        for (int i = 0; i < 4; i++)
            v[i].color = 0x64000000;
        Gfx_DrawPoly(v, 0, 0, -1, 0, 12, 0.0f, 0.0f);
        Minimap_Draw((Minimap *)BgField_GetMap(), (Marks *)(((char *)dungeonHud) + 0x150), (Vec3 *)(a + 0xA20),
            g_GameState.area, 999, 0xFF, 12, 0, 240.0f, 116.0f, 4.0f);
    }
}

struct Part {
    char p[0x34];
    float x;
    char q[0x1C];
    float y;
    char r[0x12C];
    LayoutColor col;
};

void DungeonHud_DrawFloorNumber(DungeonHud *dungeonHud)
{
    Part *p = (Part *)LayoutMob_GetPartNamed((Mob *)dungeonHud->statusMob, D_08A2940C);
    if (p) {
        LayoutMob_ShowPartNamed((Mob *)dungeonHud->statusMob, (int)D_08A29410, 0);
        int n = g_GameState.area;
        if (n != 0x3B) {
            LayoutMob_ShowPartNamed((Mob *)dungeonHud->statusMob, (int)D_08A29410, 1);
            LayoutColor c = p->col;
            int v;
            if (n == 0x70 || n == 0x6E || n == 0x49)
                n = 0;
            else
                n = Area_GetFloor(n);
            int d = Number_CountDigits(n);
            Pos2 size(19.0f, 19.0f);
            Pos2 pos(p->x, p->y);
            pos.x += size.x * 0.5f + 4.0f;
            int z = d < 2;
            Number_DrawEx(D_089BBD58, &size, &pos, n, d, 0, c.word, 0, 5, z, c.word);
        }
    }
}

typedef struct SetupLayoutObj {
    char pad00[0x48];
    Mob *statusMob;
    Mob *logMob;
    char pad50[0x114];
    char file[0x10];
} SetupLayoutObj;

void DungeonHud_SetupLayout(void *s)
{
    int p;
    int texId;
    FileBuf_Load((FileRef *)(((SetupLayoutObj *)s)->file), (int)D_089BBD98);
    ((SetupLayoutObj *)s)->statusMob = Mob_CreateOrFail(1, LayoutRes_Get(0x29, 1), -1, 0, 0);
    *((SetupLayoutObj *)s)->statusMob->packs = 0x14;
    p = Mob_FindPart(((SetupLayoutObj *)s)->statusMob->layout, D_089BBDBC);
    if (p != -1) {
        Mob_SetPartFrame(((SetupLayoutObj *)s)->statusMob->layout, p, 0x134);
        Mob_SetPartImage(((SetupLayoutObj *)s)->statusMob->layout, p, 0, 0x134000C);
    }
    p = Mob_FindPart(((SetupLayoutObj *)s)->statusMob->layout, D_089BBDCC);
    if (p != -1) {
        Mob_SetPartFrame(((SetupLayoutObj *)s)->statusMob->layout, p, 0x134);
        Mob_SetPartImage(((SetupLayoutObj *)s)->statusMob->layout, p, 0, 0x134000C);
    }
    p = Mob_FindPart(((SetupLayoutObj *)s)->statusMob->layout, D_089BBDDC);
    if (p != -1) {
        Mob_SetPartFrame(((SetupLayoutObj *)s)->statusMob->layout, p, 0x134);
        Mob_SetPartImage(((SetupLayoutObj *)s)->statusMob->layout, p, 0, 0x134000C);
    }
    p = Mob_FindPart(((SetupLayoutObj *)s)->statusMob->layout, D_089BBDEC);
    if (p != -1) {
        Mob_SetPartFrame(((SetupLayoutObj *)s)->statusMob->layout, p, 0x134);
        Mob_SetPartImage(((SetupLayoutObj *)s)->statusMob->layout, p, 0, 0x134000C);
    }
    p = Mob_FindPart(((SetupLayoutObj *)s)->statusMob->layout, D_089BBDFC);
    if (p != -1) {
        Mob_SetPartFrame(((SetupLayoutObj *)s)->statusMob->layout, p, 0x134);
        Mob_SetPartImage(((SetupLayoutObj *)s)->statusMob->layout, p, 0, 0x134000C);
    }
    p = Mob_FindPart(((SetupLayoutObj *)s)->statusMob->layout, D_089BBD48);
    if (p != -1) {
        Mob_SetPartFrame(((SetupLayoutObj *)s)->statusMob->layout, p, 0x10);
        Mob_SetPartImage(((SetupLayoutObj *)s)->statusMob->layout, p, 0, 0x10001E);
    }
    texId = -1;
    switch (g_Save.servantId) {
    case CHARA_SABER:
        texId = 0x190091;
        break;
    case CHARA_ARCHER:
        texId = 0x190092;
        break;
    case CHARA_CASTER:
        texId = 0x190093;
        break;
    case CHARA_GILGAMESH:
        texId = 0x1900A3;
        break;
    case CHARA_ELIZABETH_PARTNER:
        texId = 0x1900AE;
        break;
    }
    p = Mob_FindPart(((SetupLayoutObj *)s)->statusMob->layout, D_089BBE0C);
    if (texId != -1 && p != -1) {
        Mob_SetPartImage(((SetupLayoutObj *)s)->statusMob->layout, p, 0, texId);
    }
    p = Mob_FindPart(((SetupLayoutObj *)s)->statusMob->layout, D_089BBE18);
    if (p != -1) {
        Mob_SetPartImage(((SetupLayoutObj *)s)->statusMob->layout, p, 0, 0x190094);
    }
    ((SetupLayoutObj *)s)->logMob = Mob_CreateOrFail(1, LayoutRes_Get(0x2A, 1), -1, 0, 0);
    *((SetupLayoutObj *)s)->logMob->packs = 0x14;
    p = Mob_FindPart(((SetupLayoutObj *)s)->logMob->layout, D_089BBE24);
    if (p != -1) {
        Mob_SetPartFrame(((SetupLayoutObj *)s)->logMob->layout, p, 0x134);
        Mob_SetPartImage(((SetupLayoutObj *)s)->logMob->layout, p, 0, 0x134000C);
    }
    Task_AddChild((Task *)g_RootTask, (Task *)((SetupLayoutObj *)s));
    Task_SetPriority((Task *)((SetupLayoutObj *)s), 7);
    Task_SetEnabled((Task *)((SetupLayoutObj *)s), 0);
}

void DungeonHud_UpdateGauges(DungeonHud *dungeonHud)
{
    float var_f13;
    float var_f13_2;
    float var_f13_3;
    void *temp_a1;
    void *temp_a3;
    temp_a1 = *((void **)(((signed char *)(*((void **)(((signed char *)dungeonHud) + 0x48)))) + 4));
    temp_a3 = *((void **)(((signed char *)temp_a1) + 0x50));
    if ((*((int *)(((signed char *)(&g_Save)) + 0xEF8))) <= 0) {
        var_f13 = 0.0f;
    } else {
        var_f13 = ((float)(*((int *)(((signed char *)(&g_Save)) + 0xF00)))) /
                  ((float)(*((int *)(((signed char *)(&g_Save)) + 0xEF8))));
    }
    *((float *)(((signed char *)(*(
                    (void **)(((signed char *)(*((
                                  void **)(((signed char *)(*((void **)(((signed char *)dungeonHud) + 0x48)))) + 4)))) +
                              0x88)))) +
                0xF94)) = (float)(var_f13 * 100.0f);
    *((float *)(((signed char *)temp_a3) + 0x1AC)) =
        (float)((*((float *)(((signed char *)temp_a3) + 0x1AC))) * var_f13);
    if ((*((int *)(((signed char *)(&g_Save)) + 0xEFC))) != 0) {
        if ((*((int *)(((signed char *)(&g_Save)) + 0xEFC))) <= 0) {
            var_f13_2 = 0.0f;
        } else {
            var_f13_2 = ((float)(*((int *)(((signed char *)(&g_Save)) + 0xF04)))) /
                        ((float)(*((int *)(((signed char *)(&g_Save)) + 0xEFC))));
        }
        *((float *)(((signed char *)(*(
                        (void **)(((signed char *)(*(
                                      (void **)(((signed char *)(*((void **)(((signed char *)dungeonHud) + 0x48)))) +
                                                4)))) +
                                  0x88)))) +
                    0x1174)) = (float)(var_f13_2 * 100.0f);
        *((float *)(((signed char *)temp_a3) + 0x1E0)) =
            (float)((*((float *)(((signed char *)temp_a3) + 0x1E0))) * var_f13_2);
    }
    if ((*((short *)(((signed char *)(&g_Save)) + 0xCD6))) != 0) {
        if ((*((short *)(((signed char *)(&g_Save)) + 0xCD6))) <= 0) {
            var_f13_3 = 0.0f;
        } else {
            var_f13_3 = ((float)(*((short *)(((signed char *)(&g_Save)) + 0xCD8)))) /
                        ((float)(*((short *)(((signed char *)(&g_Save)) + 0xCD6))));
        }
        *((float *)(((signed char *)(*(
                        (void **)(((signed char *)(*(
                                      (void **)(((signed char *)(*((void **)(((signed char *)dungeonHud) + 0x48)))) +
                                                4)))) +
                                  0x88)))) +
                    0x1354)) = (float)(var_f13_3 * 100.0f);
        *((float *)(((signed char *)temp_a3) + 0x214)) =
            (float)((*((float *)(((signed char *)temp_a3) + 0x214))) * var_f13_3);
    }
}
