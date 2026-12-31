#include "game/ref.h"
#include "game/addr.h"
#include "game/render_task.h"
#include "game/dungeon_hud.h"
#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/area_funcs.h"
#include "game/array_funcs.h"
#include "game/asset_selection.h"
#include "game/bg_field_funcs.h"
#include "game/chara_globals.h"
#include "game/chara_ids.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_hud_globals.h"
#include "game/dungeon_log_funcs.h"
#include "game/event_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/game_flags.h"
#include "game/gfx_cmd_funcs.h"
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
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/number_funcs.h"
#include "game/pad.h"
#include "game/panel_surface.h"
#include "game/popup_dialog_funcs.h"
#include "game/rect.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_list_funcs.h"
#include "game/shop.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/surface_funcs.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

extern "C" {
extern REF(const char) g_DungeonHudFloorDigitPart;
extern REF(const char) g_DungeonHudFloorPart;
extern const int g_DungeonFloorDigits[10];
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

    TexBank_Load("interface/dungeon/i_dun.txb", 0x19, 0);
    TexBank_Load("interface/dungeon/i_chr_dun.txb", 0x1C, 0);
    TexBank_Load("interface/dungeon/dun_flor.txb", 0x116, 0);
    LayoutRes_Load("interface/dungeon/i_dun_main.dat", 0x29, (int)1);
    LayoutRes_Load("interface/dungeon/i_dun_mass.dat", 0x2A, (int)1);
    ResTable_Add("interface/dungeon/i_dun.mob", 0x14);

    layout = LayoutRes_Get(0x29, 1);
    Mob_MoveRootParts((Script *)layout, (const Vec3A *)position);
    layout = LayoutRes_Get(0x29, 1);
    Mob_SetFrame((Script *)layout, 0x19);
    layout = LayoutRes_Get(0x29, 1);
    Mob_SetPriority((Script *)layout, 6);

    layout = LayoutRes_Get(0x2A, 1);
    Mob_MoveRootParts((Script *)layout, (const Vec3A *)position);
    layout = LayoutRes_Get(0x2A, 1);
    Mob_SetFrame((Script *)layout, 0x19);
    layout = LayoutRes_Get(0x2A, 1);
    Mob_SetPriority((Script *)layout, 5);

    hud = 0;
    memory = Mem_New(0x2740);
    if (memory != 0) {
        DungeonHud_Ctor(memory);
        hud = memory;
    }
    g_DungeonHud = (DungeonHud *)hud;
    DungeonHud_SetupLayout((DungeonHud *)hud);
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
    if (g_DungeonHud) {
        LayoutRes_Unload(0x29);
        LayoutRes_Unload(0x2A);
        TexBank_Free(0x19);
        TexBank_Free(0x1C);
        TexBank_Free(0x116);
        ResTable_Remove(0x14);
        Mob_Delete(g_DungeonHud->statusMob);
        Mob_Delete(g_DungeonHud->logMob);
        delete ((C *)g_DungeonHud);
        g_DungeonHud = 0;
    }
}

void DungeonHud_Show(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags | DUNGEON_HUD_SHOWN);
}

void DungeonHud_Hide(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags & ~DUNGEON_HUD_SHOWN);
}

struct S2;
struct S3;
struct S4;

struct S2 {
    char pad0[0x4];
    REF(S3) layout;
};

struct S3 {
    char pad0[0x88];
    REF(S4) parts;
};

struct S4 {
    char pad0[0x14A0];
    int mapPartFlags;
};

void DungeonHud_HideMap(void)
{
    if (!g_DungeonHud)
        return;
    g_DungeonHud->flags |= DUNGEON_HUD_NO_MAP;
    if (g_DungeonHud->flags & DUNGEON_HUD_MAP_TOGGLED_OFF)
        return;
    ((S2 *)g_DungeonHud->statusMob)->layout->parts->mapPartFlags |= RENDER_TASK_NO_IMAGE;
}

void DungeonHud_ShowMap(void)
{
    if (!g_DungeonHud)
        return;
    g_DungeonHud->flags &= ~DUNGEON_HUD_NO_MAP;
    if (g_DungeonHud->flags & DUNGEON_HUD_MAP_TOGGLED_OFF)
        return;
    ((S2 *)g_DungeonHud->statusMob)->layout->parts->mapPartFlags &= ~RENDER_TASK_NO_IMAGE;
}

void DungeonHud_ShowStatus(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags & ~DUNGEON_HUD_NO_STATUS);
}

void DungeonHud_HideStatus(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags | DUNGEON_HUD_NO_STATUS);
}

void DungeonHud_LoadMinimap(void)
{
    if (g_DungeonHud)
        Minimap_Load((MinimapMarks *)&g_DungeonHud->minimapFlags);
}

void DungeonHud_ShowCounters(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->visible = 0x1;
}

void DungeonHud_HideCounters(void)
{
    if (g_DungeonHud != 0) {
        g_DungeonHud->visible = 0;
        return;
    }
}

void DungeonHud_SetEnemyFlag(int flagId, unsigned char isSet)
{
    if (g_DungeonHud)
        DungeonHud_SetMinimapEnemyFlag(g_DungeonHud, flagId, isSet);
}

void DungeonHud_ClearAllMessages(void)
{
    if (g_DungeonHud) {
        DungeonLog_Clear(g_DungeonHud);
        DungeonHud_ClearMessages(g_DungeonHud);
        Sound_StopVoice(g_Sound, 1, 0);
    }
}

void DungeonHud_ClearLog(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_Clear(g_DungeonHud);
    Sound_StopVoice(g_Sound, 0x1, 0);
}

void DungeonHud_PlayMotion2(void)
{
    if (g_DungeonHud) {
        Mob_Play(g_DungeonHud->statusMob, -1, 2, 0);
        Task_SetEnabled((Task *)g_DungeonHud, 1);
    }
}

void DungeonHud_PlayMotion3(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Mob_Play(g_DungeonHud->statusMob, -1, 0x3, 0);
}

void DungeonHud_Enable(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Task_SetEnabled((Task *)g_DungeonHud, 0x1);
}

void DungeonHud_Disable(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Task_SetEnabled((Task *)g_DungeonHud, 0);
}

void DungeonHud_PushLog(int speaker, const char *text, int voice, int time, int face)
{
    if (!g_DungeonHud)
        return;
    DungeonLog_Push(g_DungeonHud, speaker, text, voice, time, face, voice, time);
}

void DungeonHud_PushCharaMsg(int id)
{
    if (!g_DungeonHud)
        return;
    DungeonLog_PushCharaMsg(g_DungeonHud, id, id);
}

int DungeonHud_IsTalking(void)
{
    if (g_DungeonHud) {
        if (g_DungeonHud->lineVisible)
            return 1;
        return g_DungeonHud->logCount;
    }
    return 0;
}

void DungeonHud_DrawNumberAt(float range, Vec4 *pos, unsigned int damage, unsigned int kind, int side,
    unsigned int critical, void *level, int alpha)
{
    if (g_DungeonHud != 0) {
        DungeonHud_DrawWorldNumber(
            (Addr)g_DungeonHud, (Vec3WA *)((float *)pos), damage, kind, side, critical, (Addr)level, alpha, range);
    }
}

struct Obj {
    char pad0[0x44];
    REF(void) vptr;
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

void *DungeonHud_Ctor(void *hudArg)
{
    unsigned int i;
    Task_Ctor((Task *)((Obj *)hudArg), 0);
    ((Obj *)hudArg)->vptr = DungeonHud_vtable;
    __vec_new(((Obj *)hudArg)->items, 3, 0x50, Surface_Ctor);
    FileBuf_Ctor((FileRef *)(((Obj *)hudArg)->file));
    PopupDialog_CtorEx((PopupDialog *)(((Obj *)hudArg)->messagePopup), 0, 1);
    memset(((Obj *)hudArg)->minimapFlags, 0, 0xC);
    ((Obj *)hudArg)->f50 = 0;
    memset(((Obj *)hudArg)->logText, -1, 0x1020);
    memset(((Obj *)hudArg)->logSpeakers, -1, 0x80);
    memset(((Obj *)hudArg)->logFaces, 0, 0x80);
    memset(((Obj *)hudArg)->lines, 0, 0x102);
    memset(((Obj *)hudArg)->logVoices, -1, 0x80);
    ((Obj *)hudArg)->flags = 0;
    ((Obj *)hudArg)->logWrite = 0;
    ((Obj *)hudArg)->logLineTime = 0;
    ((Obj *)hudArg)->lineVisible = 0;
    ((Obj *)hudArg)->logCount = 0;
    ((Obj *)hudArg)->lineSpeaker = 0;
    ((Obj *)hudArg)->lineFace = 0;
    ((Obj *)hudArg)->lineIndex = 0;
    ((Obj *)hudArg)->lineCount = 0;
    ((Obj *)hudArg)->lineTime = -1;
    ((Obj *)hudArg)->lineTimer = -1;
    ((Obj *)hudArg)->f2734 = -1;
    memset(((Obj *)hudArg)->message, 0, 0x1020);
    memset(((Obj *)hudArg)->messageIds, -1, 0x80);
    memset(((Obj *)hudArg)->currentMessage, 0, 0x81);
    ((Obj *)hudArg)->currentMessageId = -1;
    ((Obj *)hudArg)->messageWrite = 0;
    ((Obj *)hudArg)->messageTimer = 0;
    ((Obj *)hudArg)->state = 0;
    ((Obj *)hudArg)->messageCount = 0;
    ((Obj *)hudArg)->f26A8 = 0;
    ((Obj *)hudArg)->messageSide = 0;
    ((Obj *)hudArg)->visible = true;
    for (i = 0; i < 3; i++) {
        Surface *surface = &((Obj *)hudArg)->items[i];
        Vec2W pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        (*(Vec2W *)&surface->pos) = pos;
        surface->priority = 6;
        Surface_SetResource(surface, 0x100014);
        surface->enabled = 1;
    }
    return hudArg;
}

void DungeonHud_Dtor(DungeonHud *dungeonHud, int flags)
{
    if (dungeonHud) {
        dungeonHud->vtable = DungeonHud_vtable;
        FileBuf_Release((FileBuffer *)&dungeonHud->text);
        Minimap_Release((MinimapMarks *)&dungeonHud->minimapFlags);
        PopupDialog_Dtor((PopupDialog *)dungeonHud->messagePopup, 2);
        FileBuf_Dtor((Addr)&dungeonHud->text, 2);
        __vec_delete(dungeonHud->items, 3, sizeof(Surface), Surface_Dtor, 0, 0);
        Task_Dtor((Task *)dungeonHud, 0);
        if (flags & 1)
            Mem_Free(dungeonHud);
    }
}

struct MapData {
    char pad0[0x14A0];
    unsigned int flags;
};

struct Map {
    char pad0[0x88];
    REF(MapData) data;
};

struct Holder {
    int f0;
    REF(Map) map;
};

static inline bool IsSelectPressed()
{
    return g_Pad.btn[PAD_SELECT].pressed == PAD_PRESSED;
}

void DungeonHud_Update(DungeonHud *dungeonHud)
{
    if ((g_GameState.flags & GAME_FIELD_ACTIVE) == 0)
        return;
    if ((dungeonHud->flags & DUNGEON_HUD_SHOWN) == 0 || (dungeonHud->flags & DUNGEON_HUD_SUSPENDED) != 0)
        return;
    if (g_GameState.pauseMode == 0) {
        if (!Event_IsActive() && IsSelectPressed()) {
            dungeonHud->flags ^= DUNGEON_HUD_MAP_TOGGLED_OFF;
            ((Holder *)(g_DungeonHud->statusMob))->map->data->flags ^= 4;
        }
        Mob_Update(dungeonHud->logMob);
        DungeonLog_Update(dungeonHud);
        DungeonHud_UpdateMessage(dungeonHud);
    }
    if ((dungeonHud->flags & DUNGEON_HUD_NO_STATUS) == 0) {
        Mob_Update(dungeonHud->statusMob);
        DungeonHud_UpdateGauges(dungeonHud);
        Mob_UpdateParts((MobLayout *)(dungeonHud->statusMob->layout), 0, 0, 0);
    }
    Mob_UpdateParts((MobLayout *)(dungeonHud->logMob->layout), 0, 0, 0);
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
    int messageTimer;
    switch (dungeonHud->state) {
    case 0:
        if (!DungeonHud_PopMessage(dungeonHud))
            break;
        PopupDialog_SetText((PopupDialog *)dungeonHud->messagePopup, dungeonHud->currentMessage, 0);
        dungeonHud->shownMessageId = dungeonHud->currentMessageId;
        dungeonHud->state++;
        dungeonHud->messageTimer = 0;
    case 1:
        messageTimer = dungeonHud->messageTimer;
        if ((messageTimer >= 0x1F && dungeonHud->messageCount) || dungeonHud->messageTime < messageTimer) {
            PopupDialog_SetState((PopupDialog *)dungeonHud->messagePopup, 3);
            dungeonHud->state++;
        } else {
            dungeonHud->messageTimer = messageTimer + 1;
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

void DungeonHud_ClearMessages(DungeonHud *dungeonHud)
{
    dungeonHud->messageWrite = 0;
    dungeonHud->messageTimer = 0;
    dungeonHud->state = 0;
    dungeonHud->messageCount = 0;
    dungeonHud->f26A8 = 0;
    dungeonHud->messageSide = 0;
    dungeonHud->currentMessageId = -1;
    PopupDialog_Close((PopupDialog *)dungeonHud->messagePopup);
}

void DungeonHud_DrawMessage(DungeonHud *dungeonHud)
{
#ifdef CCC_PORT
    WidePlace middle(LABEL_MIDDLE);
#endif
    if ((g_GameState.flags & GAME_FIELD_ACTIVE) && dungeonHud->state && !Event_IsActive())
        PopupDialog_Draw((PopupDialog *)dungeonHud->messagePopup);
}

void DungeonHud_SetMinimapEnemyFlag(DungeonHud *dungeonHud, int flagId, unsigned char isSet)
{
    Minimap_SetEnemyFlag((Addr)&dungeonHud->minimapFlags, flagId, isSet);
}

void DungeonHud_DrawOverlay(DungeonHud *dungeonHud)
{
#ifdef CCC_PORT
    WidePlace middle(LABEL_MIDDLE);
#endif
    Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (actor) {
        TexColorVertex verts[4];
        memset(verts, 0, sizeof(verts));
        verts[0].x = 0.0f;
        verts[0].y = 0.0f;
        verts[0].z = 0.0f;
        verts[1].x = 480.0f;
        verts[1].y = 0.0f;
        verts[1].z = 0.0f;
        verts[2].x = 0.0f;
        verts[2].y = 272.0f;
        verts[2].z = 0.0f;
        verts[3].x = 480.0f;
        verts[3].y = 272.0f;
        verts[3].z = 0.0f;
        for (int i = 0; i < 4; i++)
            verts[i].color = 0x64000000;
        Gfx_DrawPoly(verts, 0.0f, 0.0f, 0, 0, -1, 0, 12);
        Minimap_Draw((Minimap *)BgField_GetMap(), (Marks *)&dungeonHud->minimapFlags, 240.0f, 116.0f,
            (Vec3 *)&actor->position, g_GameState.area, 4.0f, 999, 0xFF, 12, 0);
    }
}

void DungeonHud_DrawFloorNumber(DungeonHud *dungeonHud)
{
    MobPart *part = LayoutMob_GetPartNamed(dungeonHud->statusMob, g_DungeonHudFloorDigitPart);
    if (part) {
        LayoutMob_ShowPartNamed(dungeonHud->statusMob, (Addr)g_DungeonHudFloorPart, 0);
        int area = g_GameState.area;
        if (area != 0x3B) {
            LayoutMob_ShowPartNamed(dungeonHud->statusMob, (Addr)g_DungeonHudFloorPart, 1);
            LayoutColor color = part->color;
            int unused;
            if (area == 0x70 || area == 0x6E || area == 0x49)
                area = 0;
            else
                area = Area_GetFloor(area);
            int digitCount = Number_CountDigits(area);
            Pos2 size(19.0f, 19.0f);
            Pos2 pos(part->x, part->y);
            pos.x += size.x * 0.5f + 4.0f;
            bool padsWithZero = digitCount < 2;
            Number_DrawEx((int *)g_DungeonFloorDigits, (Vec2A *)&size, (Vec2A *)&pos, area, digitCount, 0, color.word,
                0, 5, padsWithZero, color.word);
        }
    }
}

void DungeonHud_SetupLayout(DungeonHud *dungeonHud)
{
    int part;
    int texId;
    FileBuf_Load(&dungeonHud->text, (Addr) "interface/dungeon/i_dun_sysmsg.bin");
    dungeonHud->statusMob = Mob_CreateOrFail(1, LayoutRes_Get(0x29, 1), -1, 0, 0);
    *dungeonHud->statusMob->packs = 0x14;
    part = Mob_FindPart(dungeonHud->statusMob->layout, "sta_base_svt");
    if (part != -1) {
        Mob_SetPartFrame(dungeonHud->statusMob->layout, part, 0x134);
        Mob_SetPartImage(dungeonHud->statusMob->layout, part, 0, 0x134000C);
    }
    part = Mob_FindPart(dungeonHud->statusMob->layout, "sta_base_mst");
    if (part != -1) {
        Mob_SetPartFrame(dungeonHud->statusMob->layout, part, 0x134);
        Mob_SetPartImage(dungeonHud->statusMob->layout, part, 0, 0x134000C);
    }
    part = Mob_FindPart(dungeonHud->statusMob->layout, "gauge_base00");
    if (part != -1) {
        Mob_SetPartFrame(dungeonHud->statusMob->layout, part, 0x134);
        Mob_SetPartImage(dungeonHud->statusMob->layout, part, 0, 0x134000C);
    }
    part = Mob_FindPart(dungeonHud->statusMob->layout, "gauge_base01");
    if (part != -1) {
        Mob_SetPartFrame(dungeonHud->statusMob->layout, part, 0x134);
        Mob_SetPartImage(dungeonHud->statusMob->layout, part, 0, 0x134000C);
    }
    part = Mob_FindPart(dungeonHud->statusMob->layout, "gauge_base02");
    if (part != -1) {
        Mob_SetPartFrame(dungeonHud->statusMob->layout, part, 0x134);
        Mob_SetPartImage(dungeonHud->statusMob->layout, part, 0, 0x134000C);
    }
    part = Mob_FindPart(dungeonHud->statusMob->layout, "sg_bg");
    if (part != -1) {
        Mob_SetPartFrame(dungeonHud->statusMob->layout, part, 0x10);
        Mob_SetPartImage(dungeonHud->statusMob->layout, part, 0, 0x10001E);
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
    part = Mob_FindPart(dungeonHud->statusMob->layout, "svt_name");
    if (texId != -1 && part != -1) {
        Mob_SetPartImage(dungeonHud->statusMob->layout, part, 0, texId);
    }
    part = Mob_FindPart(dungeonHud->statusMob->layout, "mst_name");
    if (part != -1) {
        Mob_SetPartImage(dungeonHud->statusMob->layout, part, 0, 0x190094);
    }
    dungeonHud->logMob = Mob_CreateOrFail(1, LayoutRes_Get(0x2A, 1), -1, 0, 0);
    *dungeonHud->logMob->packs = 0x14;
    part = Mob_FindPart(dungeonHud->logMob->layout, "mass_bg");
    if (part != -1) {
        Mob_SetPartFrame(dungeonHud->logMob->layout, part, 0x134);
        Mob_SetPartImage(dungeonHud->logMob->layout, part, 0, 0x134000C);
    }
    Task_AddChild(g_RootTask, (Task *)dungeonHud);
    Task_SetPriority((Task *)dungeonHud, 7);
    Task_SetEnabled((Task *)dungeonHud, 0);
}

#define Rate(value, max) (max <= 0 ? 0.0f : (float)value / (float)max)

void DungeonHud_UpdateGauges(DungeonHud *dungeonHud)
{
    MobKey *keys = (MobKey *)((MobLayout *)dungeonHud->statusMob->layout)->keys;
    float rate;
    rate = Rate(g_Save.servantHp, g_Save.servantMaxHp);
    ((MobLayout *)dungeonHud->statusMob->layout)->parts[8].scaleX = rate * 100.0f;
    keys[8].scaleX = keys[8].scaleX * rate;
    if (g_Save.servantMaxMp != 0) {
        float mpRate = Rate(g_Save.servantMp, g_Save.servantMaxMp);
        ((MobLayout *)dungeonHud->statusMob->layout)->parts[9].scaleX = mpRate * 100.0f;
        keys[9].scaleX *= mpRate;
    }
    if (g_Save.masterMaxMp != 0) {
        float masterRate = Rate(g_Save.masterMp, g_Save.masterMaxMp);
        ((MobLayout *)dungeonHud->statusMob->layout)->parts[10].scaleX = masterRate * 100.0f;
        keys[10].scaleX *= masterRate;
    }
}

void DungeonHud_DrawMinimap(DungeonHud *dungeonHud)
{
    if (BgField_GetMap()) {
        void *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
        MobPart *mapPart = &(((MobLayout *)(dungeonHud->statusMob)->layout)->parts)[11];
        struct Vec3A pos;
        struct Rect clip;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        if (actor)
            Actor_GetPos((Actor *)actor, &pos);
        float fade = mapPart->color.rgba[3] * 255.0f / 128.0f;
        clip.x = (int)(mapPart->mtx[12] + 4.0f);
        clip.y = (int)(mapPart->mtx[13] + 4.0f);
        int alpha = (int)fade;
        clip.w = (int)(mapPart->mtx[12] + 65.0f);
        clip.h = (int)(mapPart->mtx[13] + 65.0f);
        GfxCmd_PushScissor(0.0f, 0.0f, &clip, 0, 6);
        Minimap_Draw((Minimap *)((void *)BgField_GetMap()), (Marks *)&g_DungeonHud->minimapFlags,
            mapPart->mtx[12] + 35.0f, mapPart->mtx[13] + 35.0f, (Vec3 *)&pos, g_GameState.area, 4.0f, 5, alpha, 6, 0);
        clip.x = 0;
        clip.y = 0;
        clip.w = 480;
        clip.h = 272;
        GfxCmd_PushScissor(0.0f, 0.0f, &clip, 0, 6);
    }
}

void DungeonHud_Draw(DungeonHud *dungeonHud)
{
    if (!(g_GameState.flags & GAME_FIELD_ACTIVE))
        return;
    if (!(dungeonHud->flags & DUNGEON_HUD_SHOWN))
        return;
    if (dungeonHud->flags & DUNGEON_HUD_SUSPENDED)
        return;
#ifdef CCC_PORT
    WidePlace edges(LABEL_EDGE);
#endif
    if (!(dungeonHud->flags & DUNGEON_HUD_NO_STATUS)) {
        Addr idx = LayoutMob_FindPart(dungeonHud->statusMob, "sg_bg");
        AssetSelection sel;
        sel = SgList_GetCurrent();
        LayoutMob_ShowPart(((Mob *)dungeonHud->statusMob), (void *)idx, sel.unlocked);
        Mob_Draw(dungeonHud->statusMob->layout, 0, 0.0f, 0.0f);
        DungeonHud_DrawCounters(dungeonHud);
        SgEntry_Dtor(&sel, 2);
    }
    if (!(dungeonHud->flags & DUNGEON_HUD_NO_LOG)) {
        DungeonLog_Draw(dungeonHud);
        DungeonHud_DrawMessage(dungeonHud);
    }
    if (dungeonHud->flags & DUNGEON_HUD_NO_STATUS)
        return;
    if (dungeonHud->flags & DUNGEON_HUD_MAP_TOGGLED_OFF) {
        if (!Event_IsActive() && !(dungeonHud->flags & DUNGEON_HUD_NO_MAP))
            DungeonHud_DrawOverlay(dungeonHud);
    } else if (!(dungeonHud->flags & DUNGEON_HUD_NO_MAP)) {
        DungeonHud_DrawMinimap(dungeonHud);
    }
    DungeonHud_DrawFloorNumber(dungeonHud);
    DungeonHud_DrawSgIcons(dungeonHud);
}
