#include "game/ref.h"
#include "game/addr.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
#include "game/layout_parts.h"
#include "game/my_room.h"
#include "game/actor_flags.h"
#include "game/actor_funcs.h"
#include "game/array_funcs.h"
#include "game/asset_buffer.h"
#include "game/backlog_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_viewer_funcs.h"
#include "game/chunk_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/gallery_funcs.h"
#include "game/game_globals.h"
#include "game/item_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/mob.h"
#include "game/my_room_funcs.h"
#include "game/my_room_globals.h"
#include "game/my_room_item_funcs.h"
#include "game/my_room_param.h"
#include "game/my_room_state_funcs.h"
#include "game/my_room_task_funcs.h"
#include "game/my_room_task_globals.h"
#include "game/named_id.h"
#include "game/new_size.h"
#include "game/npc_pack_funcs.h"
#include "game/pak_funcs.h"
#include "game/player_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/screen_filter_funcs.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/sg_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/state_of.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_globals.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern REF(const char) g_MyRoomCharaPart;
extern StateOf<MyRoomParam> *MyRoomState_Ctor(StateOf<MyRoomParam> *s);
extern REF(const char) g_MyRoomPickerFontParts[12];
extern int g_MyRoomPickerColorParts[12];
extern struct Vec2 g_MyRoomTextSize;
extern const ScreenStateFunc MyRoom_CommitParam_method, MyRoom_LoadAssets2_method, MyRoom_UpdateSelect_method,
    MyRoom_StartOpen_method;
extern ScreenStateFunc MyRoom_NoState_method;
}

int MyRoom_CountCostumes(int charaId)
{
    int count = 0;
    int total = Item_CountOwnedInCategory(2);
    int index = 0;
    int owned;
    for (; index < total; ++index) {
        owned = 0;
        int *item = (int *)Item_GetOwnedInCategory(index, 2, &owned);
        if (!item)
            continue;
        if (charaId == 0 || charaId == 1) {
            if (Item_IsPlayerCostume(item[0], item[1], charaId))
                ++count;
        } else if (charaId == CHARA_SABER || charaId == CHARA_ARCHER || charaId == CHARA_CASTER ||
                   charaId == CHARA_GILGAMESH) {
            if (Item_IsServantCostume(item[0], item[1], charaId))
                ++count;
        }
    }
    return count;
}

struct Item {
    int kind;
    int id;
};

int MyRoom_CountExtraItems(int playerId)
{
    int found = 0;
    int count = Item_CountOwnedInCategory(2);
    for (int i = 0; i < count; i++) {
        int owned = 0;
        Item *item = (Item *)Item_GetOwnedInCategory(i, 2, &owned);
        if (!item)
            continue;
        if (playerId == 0) {
            if (Item_IsRoomExtra(item->kind, item->id, 0))
                found++;
        } else if (playerId == 1) {
            if (Item_IsRoomExtra(item->kind, item->id, 1))
                found++;
        }
    }
    return found;
}

int MyRoom_CountOwnedCostumes(int playerId)
{
    int count = 0;
    int total = Item_CountOwnedInCategory(2);
    int i = 0;
    int owned;

    for (; i < total; ++i) {
        owned = 0;
        int *item = (int *)Item_GetOwnedInCategory(i, 2, &owned);
        if (!item)
            continue;
        if (playerId == 0) {
            if (Item_IsRoomCostume(item[0], item[1], 0))
                ++count;
            else if (Item_IsRoomExtra(item[0], item[1], 0))
                ++count;
        } else if (playerId == 1) {
            if (Item_IsRoomCostume(item[0], item[1], 1))
                ++count;
            else if (Item_IsRoomExtra(item[0], item[1], 1))
                ++count;
        }
    }
    return count;
}

bool MyRoom_Open(void)
{
    if (!g_MyRoom) {
        struct MyRoom *myRoom = 0;
        struct MyRoom *created = (struct MyRoom *)Mem_New(0x5F0);
        if (created) {
            MyRoom_Ctor(created);
            myRoom = created;
        }
        g_MyRoom = myRoom;
    }
    return g_MyRoom != 0;
}

void MyRoom_Detach(void)
{
    if (g_MyRoom) {
        g_MyRoom->done = 1;
        g_MyRoom = 0;
    }
}

void MyRoom_Close(void)
{
    if (!(g_MyRoom == 0)) {
        MyRoom_Unload(g_MyRoom);
        MyRoom_CommitParam(g_MyRoom);
    }
    MyRoom_Detach();
}

int MyRoom_IsClosed(void)
{
    return (*(unsigned int *)&g_MyRoom) < 1;
}

int MyRoom_IsReady(void)
{
    if (g_MyRoom == 0) {
        return 0;
    }
    return g_MyRoom->ready;
}

Addr MyRoom_Get(void)
{
    return (Addr)g_MyRoom;
}

int MyRoom_GetResult(MyRoom *myRoom)
{
    return myRoom->result;
}

unsigned char MyRoom_IsChanged(MyRoom *myRoom)
{
    return myRoom->changed;
}

void MyRoom_ClearChanged(MyRoom *myRoom)
{
    myRoom->changed = 0;
}

void MyRoom_SetIconVisible(MyRoom *myRoom, bool isVisible)
{
    myRoom->iconVisible = isVisible;
}

void MyRoom_PlayMotion(MyRoom *myRoom, int id, bool keepsMotion, bool reversed)
{
    int usesMain = 0;
    switch (id) {
    case 7:
    case 9:
        Se_Play(0x21A);
    case 8:
        usesMain = 1;
        break;
    }
    if (usesMain) {
        Layout_ClearFlags(&myRoom->main, g_LayoutHidden);
        if (keepsMotion)
            Layout_TryPlayMotion(&myRoom->main, id, 1, reversed);
        else
            Layout_PlayMotion(&myRoom->main, id, 1, reversed);
        Layout_Update(&myRoom->main);
    } else {
        Layout_SetFlags(&myRoom->main, g_LayoutHidden);
        if (keepsMotion)
            Layout_TryPlayMotion(&myRoom->background, id, 1, reversed);
        else
            Layout_PlayMotion(&myRoom->background, id, 1, reversed);
    }
}

bool MyRoom_CheckMotionStop(MyRoom *room)
{
    if (Layout_HasFlags(&room->main, g_LayoutHidden))
        return Layout_IsMotionStop(&room->background);
    else
        return Layout_IsMotionStop(&room->main);
}

int MyRoom_LoadAssets(MyRoom *myRoom)
{
    char buf[64];
    int id;
    memset(buf, 0, 0x40);
    if (g_Save.servantId == CHARA_SABER) {
        sprintf(buf, "%s%s", "interface/myroom/", "mr_ner.txb");
        id = 0x29A;
    } else if (g_Save.servantId == CHARA_ARCHER) {
        sprintf(buf, "%s%s", "interface/myroom/", "mr_emi.txb");
        id = 0x29B;
    } else if (g_Save.servantId == CHARA_CASTER) {
        sprintf(buf, "%s%s", "interface/myroom/", "mr_tam.txb");
        id = 0x29C;
    } else {
        sprintf(buf, "%s%s", "interface/myroom/", "mr_gil.txb");
        id = 0x29D;
    }
    if (TexBank_Load(buf, id, 0) == 0) {
        return 0;
    }
    return 1;
}

void MyRoom_FreeTexBank(MyRoom *myRoom)
{
    int bank;
    if (g_Save.servantId == CHARA_SABER)
        bank = 0x29A;
    else if (g_Save.servantId == CHARA_ARCHER)
        bank = 0x29B;
    else if (g_Save.servantId == CHARA_CASTER)
        bank = 0x29C;
    else
        bank = 0x29D;
    TexBank_Free(bank);
}

void MyRoom_LoadAssets2(MyRoom *myRoom)
{
    switch (myRoom->state.phase) {
    case 0:
        g_MyRoomPos.data = 0;
        g_MyRoomPos.size = 0;
        if (MyRoom_LoadAssets(myRoom) == 0) {
            MyRoom_SetState(&myRoom->state, MyRoom_Unload_method, 0);
            return;
        }
        if (LayoutRes_Load("interface/myroom/myroom_all.dat", 0x442, 1) == 0 ||
            LayoutRes_Load("interface/myroom/myroom_curtain.dat", 0x445, 1) == 0 ||
            ResTable_Add("interface/myroom/myroom_mot.mob", 0x442) == 0 ||
            TexBank_Load("interface/myroom/myroom.txb", 0x299, 0) == 0) {
            MyRoom_SetState(&myRoom->state, MyRoom_Unload_method, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x442) != 0 && LayoutRes_CenterScripts(0x445) != 0) {
            Sound_LoadBank(g_Sound, 4);
            Sound_LoadBank(g_Sound, 0x58);
            MyRoom_SetPhase((MyRoom *)&myRoom->state, 1);
            break;
        }
        MyRoom_SetState(&myRoom->state, MyRoom_Unload_method, 0);
        return;
    case 1:
        if (FileRef_Load((Addr) "interface/myroom/msg.bin", (FileRef *)&g_MyRoomPos.data, (Addr)&g_MyRoomPos.size) ==
            0) {
            MyRoom_SetState(&myRoom->state, MyRoom_Unload_method, 0);
            break;
        }
        FileRef_Set((PopupDialog *)myRoom->file, (Addr)g_MyRoomPos.data, g_MyRoomPos.size);
        MyRoom_SetState(&myRoom->state, MyRoom_UpdateOpen_method, 0);
        return;
    }
}

void MyRoom_StartOpen(MyRoom *myRoom)
{
    if (myRoom->state.phase == 0)
        MyRoom_SetState(&myRoom->state, MyRoom_Unload_method, 0);
}

struct B {
    char pad[0x34];
    char done;
    char pad35[0x44 - 0x35];
    VTABLE
    VIRTUAL_DTOR(B);
};

void MyRoom_Unload(MyRoom *myRoom)
{
    B *view = (B *)myRoom->view;
    if (view)
        view->done = 1;
    if (myRoom->view) {
        delete (B *)myRoom->view;
        myRoom->view = 0;
    }
    Player_ReleaseModel();
    NpcPack_Release();
    Layout_Release(&myRoom->main);
    Layout_Release(&myRoom->background);
    FileRef_Free((FileRef *)&g_MyRoomPos);
    g_MyRoomPos.data = 0;
    g_MyRoomPos.size = 0;
    FileRef_Free((FileRef *)&g_MyRoomPos);
    Sound_FreeBank(g_Sound, 4);
    Sound_FreeBank(g_Sound, 0x58);
    MyRoom_FreeTexBank(myRoom);
    TexBank_Free(0x299);
    ResTable_Remove(0x442);
    LayoutRes_Unload(0x445);
    LayoutRes_Unload(0x442);
    MyRoom_SetState(&myRoom->state, MyRoom_CommitParam_method, 0);
}

void MyRoom_CommitParam(MyRoom *myRoom)
{
    struct MyRoomParam next;
    next.cursor = myRoom->param.cursor;
    next.nextCursor = myRoom->param.nextCursor;
    next.glassColumn = myRoom->param.glassColumn;
    next.glassRow = myRoom->param.glassRow;
    next.legColumn = myRoom->param.legColumn;
    next.legRow = myRoom->param.legRow;
    next.finished = 1;
    MyRoom_SetParam(&myRoom->state, &next);
}

int MyRoom_HasFlag4A(MyRoom *myRoom)
{
    int r0 = Flag_Get(0x4A);
    if (r0 == 0) {
        return 0;
    }
    return 0x1;
}

int MyRoom_HasFlag4B(MyRoom *myRoom)
{
    int r0 = Flag_Get(0x4B);
    if (r0 == 0) {
        return 0;
    }
    return 0x1;
}

int MyRoom_HasFlag7D(MyRoom *myRoom)
{
    int r0 = Flag_Get(0x7D);
    if (r0 == 0) {
        return 0;
    }
    return 0x1;
}

void MyRoom_StartClose(Addr room)
{
    Layout_PlayMotion((Layout *)(room + 80), 0x5, 0x1, 0);
    MyRoom_SetPhase((MyRoom *)(room + 272), 0x2);
}

#define COPY_PARAM(to, from)                                                                                           \
    to.cursor = from.cursor;                                                                                           \
    to.glassColumn = from.glassColumn;                                                                                 \
    to.glassRow = from.glassRow;                                                                                       \
    to.legColumn = from.legColumn;                                                                                     \
    to.legRow = from.legRow;                                                                                           \
    to.finished = from.finished

void MyRoom_BackToTop(MyRoom *myRoom)
{
    struct MyRoomParam next;
    COPY_PARAM(next, myRoom->param);
    next.nextCursor = myRoom->params[0];
    MyRoom_SetParam(&myRoom->state, &next);
    myRoom->page = 0;
    myRoom->pendingResult = 7;
    Layout_PlayMotion(&myRoom->background, 4, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 1);
}

void MyRoom_OpenPage1(MyRoom *myRoom)
{
    struct MyRoomParam next;
    COPY_PARAM(next, myRoom->param);
    next.nextCursor = myRoom->params[1];
    MyRoom_SetParam(&myRoom->state, &next);
    myRoom->page = 1;
    Layout_PlayMotion(&myRoom->background, 3, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 1);
}

void MyRoom_OpenPage1Alt(MyRoom *myRoom)
{
    struct MyRoomParam next;
    COPY_PARAM(next, myRoom->param);
    next.nextCursor = myRoom->params[1];
    MyRoom_SetParam(&myRoom->state, &next);
    myRoom->page = 1;
    Layout_PlayMotion(&myRoom->background, 3, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 1);
}

void MyRoom_OpenPage2(MyRoom *myRoom)
{
    struct MyRoomParam next;
    COPY_PARAM(next, myRoom->param);
    next.nextCursor = myRoom->params[2];
    MyRoom_SetParam(&myRoom->state, &next);
    myRoom->page = 2;
    Layout_PlayMotion(&myRoom->background, 11, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 14);
}

void MyRoom_OpenPage4(MyRoom *myRoom)
{
    struct MyRoomParam next;
    COPY_PARAM(next, myRoom->param);
    next.nextCursor = myRoom->params[4];
    MyRoom_SetParam(&myRoom->state, &next);
    myRoom->page = 4;
    Layout_PlayMotion(&myRoom->background, 13, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 17);
}

void MyRoom_OpenPage5(MyRoom *myRoom)
{
    struct MyRoomParam next;
    COPY_PARAM(next, myRoom->param);
    next.nextCursor = myRoom->params[5];
    MyRoom_SetParam(&myRoom->state, &next);
    myRoom->page = 5;
    Layout_PlayMotion(&myRoom->background, 15, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 20);
}

void MyRoom_ReturnToPage4(MyRoom *myRoom)
{
    struct MyRoomParam next;
    COPY_PARAM(next, myRoom->param);
    next.nextCursor = myRoom->params[4];
    MyRoom_SetParam(&myRoom->state, &next);
    myRoom->page = 4;
    Layout_PlayMotion(&myRoom->background, 17, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 23);
}

void MyRoom_ReturnToPage4Alt(MyRoom *myRoom)
{
    struct MyRoomParam next;
    COPY_PARAM(next, myRoom->param);
    next.nextCursor = myRoom->params[4];
    MyRoom_SetParam(&myRoom->state, &next);
    myRoom->page = 4;
    Layout_PlayMotion(&myRoom->background, 17, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 23);
}

void MyRoom_OpenCostumePage(MyRoom *myRoom)
{
    struct MyRoomParam next;
    next.cursor = myRoom->param.cursor;
    next.nextCursor = myRoom->param.nextCursor;
    next.glassColumn = myRoom->param.glassColumn;
    next.glassRow = myRoom->param.glassRow;
    next.legColumn = myRoom->param.legColumn;
    next.legRow = myRoom->param.legRow;
    next.finished = myRoom->param.finished;
    switch (g_Save.playerId) {
    case 0:
        next.nextCursor = myRoom->params[7];
        myRoom->page = 7;
        break;
    case 1:
        next.nextCursor = myRoom->params[9];
        myRoom->page = 9;
        break;
    }
    MyRoom_SetParam(&myRoom->state, &next);
    Layout_PlayMotion(&myRoom->background, 0x13, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 0x1A);
}

#define GREY_OUT(color)                                                                                                \
    color.r = 0x96;                                                                                                    \
    color.g = 0x96;                                                                                                    \
    color.b = 0x96
#define HIGHLIGHT(color)                                                                                               \
    color.r = 0xD;                                                                                                     \
    color.g = 0x30;                                                                                                    \
    color.b = 0x48
#define DRAW_HELP(file, id)                                                                                            \
    const char *help = (const char *)Chunk_Find(file, id);                                                             \
    if (help) {                                                                                                        \
        Vec2Zero helpPos;                                                                                              \
        LayoutColor helpColor;                                                                                         \
        Layout_ReadPartPos(&myRoom->background, "help01", helpPos);                                                    \
        helpPos.y += g_LayoutTextScale.y * 0.5f;                                                                       \
        helpColor = Layout_GetPartColorNamed(&myRoom->background, "help01");                                           \
        Layout_DrawText(                                                                                               \
            &myRoom->background, (const Vec2 *)&helpPos, &g_LayoutTextScale, help, helpColor.word, 0x10, 3);           \
    }

void MyRoom_DrawPage0(MyRoom *myRoom)
{
    int i;
    int *cursor = &myRoom->param.cursor;
    struct MyRoomItem *topItems = myRoom->topItems;
    for (i = 0; i < myRoom->topCount; i++, topItems++) {
        const char *text = (const char *)Chunk_Find((int *)(myRoom->file), topItems->textId);
        const char *name = topItems->name;
        if (text && name) {
            Vec2Zero pos;
            LayoutColor color;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            color = Layout_GetPartColorNamed(&myRoom->background, name);
            if (*cursor == i) {
                HIGHLIGHT(color);
                DRAW_HELP((int *)(myRoom->file), topItems->helpTextId);
                MyRoom_HighlightPart(myRoom, topItems->part, i == 0);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                text, color.word, 0x10, 3);
        }
    }
}

void MyRoom_DrawPage2(MyRoom *myRoom)
{
    int i;
    int *cursor = &myRoom->param.cursor;
    struct MyRoomItem *item = myRoom->playerCostumes;
    for (i = 0; i < myRoom->playerCostumeCount; i++, item++) {
        const char *text = (const char *)Chunk_Find((int *)(myRoom->file), item->textId);
        const char *name = item->name;
        if (text && name) {
            Vec2Zero pos;
            LayoutColor color;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            color = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsPlayerCostume(myRoom, item->costumeId)) {
                GREY_OUT(color);
            } else if (*cursor == i) {
                HIGHLIGHT(color);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                text, color.word, 0x10, 3);
            if (*cursor == i) {
                DRAW_HELP((int *)(myRoom->file), item->helpTextId);
                MyRoom_HighlightPart(myRoom, item->part, false);
            }
        }
    }
}

void MyRoom_DrawPage3(MyRoom *myRoom)
{
    int i;
    int *cursor = &myRoom->param.cursor;
    struct MyRoomItem *item = myRoom->servantCostumes;
    for (i = 0; i < myRoom->servantCostumeCount; i++, item++) {
        const char *text = (const char *)Chunk_Find((int *)(myRoom->file), item->textId);
        const char *name = item->name;
        if (text && name) {
            Vec2Zero pos;
            LayoutColor color;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            color = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsServantCostume(myRoom, item->costumeId)) {
                GREY_OUT(color);
            } else if (*cursor == i) {
                HIGHLIGHT(color);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                text, color.word, 0x10, 3);
            if (*cursor == i) {
                DRAW_HELP((int *)(myRoom->file), item->helpTextId);
                MyRoom_HighlightPart(myRoom, item->part, false);
            }
        }
    }
}

void MyRoom_DrawPage1(MyRoom *myRoom)
{
    int i;
    int *cursor = &myRoom->param.cursor;
    for (i = 0; i < 3; i++) {
        const char *text = (const char *)Chunk_Find((int *)(myRoom->file), i + 0xA);
        if (text) {
            Vec2Zero pos;
            LayoutColor color;
            Layout_GetPartPos(
                &myRoom->background, Layout_FindPart(&myRoom->background, g_MyRoomFontParts[i]), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            color = Layout_GetPartColorNamed(&myRoom->background, g_MyRoomFontParts[i]);
            if (*cursor == i) {
                HIGHLIGHT(color);
                DRAW_HELP((int *)(myRoom->file), i + 0x3F2);
                MyRoom_HighlightPart(myRoom, g_MyRoomRows[i].part, false);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                text, color.word, 0x10, 3);
        }
    }
}

void MyRoom_DrawPage4(MyRoom *myRoom)
{
    int i;
    int *cursor = &myRoom->param.cursor;
    struct MyRoomItem *item = myRoom->items3;
    for (i = 0; i < myRoom->items3Count; i++, item++) {
        const char *text = (const char *)Chunk_Find((int *)(myRoom->file), item->textId);
        const char *name = item->name;
        if (text && name) {
            Vec2Zero pos;
            LayoutColor color;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            color = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsServantCostume(myRoom, item->costumeId)) {
                GREY_OUT(color);
            } else if (*cursor == i) {
                HIGHLIGHT(color);
                DRAW_HELP((int *)(myRoom->file), item->helpTextId);
                MyRoom_HighlightPart(myRoom, item->part, false);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                text, color.word, 0x10, 3);
        }
    }
}

void MyRoom_DrawPage5(MyRoom *myRoom)
{
    int i;
    int *cursor = &myRoom->param.cursor;
    for (i = 0; i < 3; i++) {
        const char *text = (const char *)Chunk_Find((int *)(myRoom->file), i + 0x50);
        if (text) {
            Vec2Zero pos;
            LayoutColor color;
            Layout_GetPartPos(
                &myRoom->background, Layout_FindPart(&myRoom->background, g_MyRoomFontParts[i]), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            color = Layout_GetPartColorNamed(&myRoom->background, g_MyRoomFontParts[i]);
            if (*cursor == i) {
                HIGHLIGHT(color);
                DRAW_HELP((int *)(myRoom->file), i + 0x438);
                MyRoom_HighlightPart(myRoom, g_MyRoomRows[i].part, false);
            }
            if (!MyRoom_HasAccessory(myRoom) && i == 2) {
                GREY_OUT(color);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                text, color.word, 0x10, 3);
        }
    }
}

void MyRoom_DrawPage7(MyRoom *myRoom)
{
    int i;
    int *cursor = &myRoom->param.cursor;
    struct MyRoomItem *item = myRoom->maleItems;
    for (i = 0; i < myRoom->maleItemCount; i++, item++) {
        const char *text = (const char *)Chunk_Find((int *)(myRoom->file), item->textId);
        const char *name = item->name;
        if (text && name) {
            Vec2Zero pos;
            LayoutColor color;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            color = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsPlayerItem(myRoom, item->costumeId)) {
                GREY_OUT(color);
            } else if (*cursor == i) {
                HIGHLIGHT(color);
                MyRoom_HighlightPart(myRoom, item->part, false);
            }
            if (!MyRoom_HasOtherCostume(myRoom) && i == myRoom->maleItemCount - 1) {
                GREY_OUT(color);
            }
            if (*cursor == i) {
                DRAW_HELP((int *)(myRoom->file), item->helpTextId);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                text, color.word, 0x10, 3);
        }
    }
}

void MyRoom_DrawPage9(MyRoom *myRoom)
{
    int i;
    int *cursor = &myRoom->param.cursor;
    struct MyRoomItem *item = myRoom->femaleItems;
    for (i = 0; i < myRoom->femaleItemCount; i++, item++) {
        const char *text = (const char *)Chunk_Find((int *)(myRoom->file), item->textId);
        const char *name = item->name;
        if (text && name) {
            Vec2Zero pos;
            LayoutColor color;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            color = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsPlayerItem(myRoom, item->costumeId)) {
                GREY_OUT(color);
            } else if (*cursor == i) {
                HIGHLIGHT(color);
                MyRoom_HighlightPart(myRoom, item->part, false);
            }
            if (!MyRoom_HasOtherCostume(myRoom) && i == myRoom->femaleItemCount - 1) {
                GREY_OUT(color);
            }
            if (*cursor == i) {
                DRAW_HELP((int *)(myRoom->file), item->helpTextId);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                text, color.word, 0x10, 3);
        }
    }
}

void MyRoom_HighlightPart(MyRoom *myRoom, const char *name, unsigned char withIcon)
{
    Layout *layout = &myRoom->background;
    LayoutColor color = Layout_GetPartColorNamed(layout, name);
    color.rgba[0] = 0xD;
    color.rgba[1] = 0x30;
    color.rgba[2] = 0x48;
    Layout_SetPartColorNamed(layout, name, color);
    if (withIcon) {
        LayoutColor iconColor = Layout_GetPartColorNamed(layout, "icon");
        iconColor.rgba[0] = 0xD;
        iconColor.rgba[1] = 0x30;
        iconColor.rgba[2] = 0x48;
        Layout_SetPartColorNamed(layout, "icon", iconColor);
    }
}

int MyRoom_IsPlayerCostume(MyRoom *myRoom, int costumeId)
{
    unsigned int worn = -1;
    switch (g_Save.playerOutfit) {
    case 0:
        worn = 8;
        break;
    case 1:
        worn = 9;
        break;
    case 2:
        worn = 0xA;
        break;
    case 3:
        worn = 0xB;
        break;
    }
    if (costumeId != worn)
        return 0;
    return 1;
}

int MyRoom_IsServantCostume(MyRoom *myRoom, int costumeId)
{
    unsigned int worn = -1;
    switch (g_Save.servantCostume) {
    case 0:
        worn = 0xE;
        break;
    case 1:
        worn = 0xF;
        break;
    case 2:
        worn = 0x10;
        break;
    case 3:
        worn = 0x11;
        break;
    case 4:
        worn = 0x12;
        break;
    }
    if (costumeId != worn)
        return 0;
    return 1;
}

int MyRoom_IsPlayerItem(MyRoom *myRoom, int costumeId)
{
    Actor *actor = Actor_FindById(g_Save.playerId);
    if (!actor)
        return 0;
    unsigned int worn = -1;
    if (g_Save.playerId == 0) {
        switch (Actor_GetMaleCostumePart1(actor)) {
        case 0:
            worn = 0x1A;
            break;
        case 1:
            worn = 0x1B;
            break;
        case 2:
            worn = 0x1C;
            break;
        case 3:
            worn = 0x1D;
            break;
        case 4:
            worn = 0x1E;
            break;
        }
    } else if (g_Save.playerId == 1) {
        switch (Actor_GetFemaleCostumePart1(actor)) {
        case 0:
            worn = 0x20;
            break;
        case 1:
            worn = 0x21;
            break;
        case 2:
            worn = 0x22;
            break;
        case 3:
            worn = 0x23;
            break;
        case 4:
            worn = 0x24;
            break;
        }
    }
    if (costumeId != worn)
        return 0;
    return 1;
}

int MyRoom_HasAccessory(MyRoom *myRoom)
{
    Addr player = (Addr)Actor_FindById(g_Save.playerId);
    if (player == 0) {
        return 0;
    }
    int hasAccessory = Actor_HasAccessory((Actor *)player);
    return hasAccessory;
}

int MyRoom_HasOtherCostume(MyRoom *myRoom)
{
    Addr player = (Addr)Actor_FindById(g_Save.playerId);
    if (player == 0) {
        return 0;
    }
    int hasOtherCostume = Actor_HasOtherCostume((Actor *)player);
    return hasOtherCostume;
}

void MyRoom_SetViewerActive(MyRoom *myRoom, unsigned char isActive)
{
    unsigned char wasActive = myRoom->viewerActive;
    Actor *actor;
    if (isActive == 1) {
        ScreenFilter_SetEnabled(0);
        actor = Actor_FindById(g_Save.playerId);
        if (actor != 0)
            actor->stateFlags &= ~(ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED);
        actor = Actor_FindById(g_Save.servantId);
        if (actor != 0)
            actor->stateFlags |= ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED;
        myRoom->viewerActive = 1;
        if (wasActive != myRoom->viewerActive)
            FieldObj_PushDrawFlags(1);
    } else {
        ScreenFilter_SetEnabled(1);
        actor = Actor_FindById(g_Save.playerId);
        if (actor != 0)
            actor->stateFlags |= ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED;
        actor = Actor_FindById(g_Save.servantId);
        if (actor != 0)
            actor->stateFlags &= ~(ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED);
        myRoom->viewerActive = 0;
        if (wasActive != myRoom->viewerActive)
            FieldObj_PopDrawFlags();
    }
    if (myRoom->view != 0)
        CharaViewer_SetActive((CharaViewer *)myRoom->view, myRoom->viewerActive);
}

static inline void SetPos(Layout *layout, const Pos2W &pos)
{
    *(Pos2W *)&layout->pos = pos;
}

#define PAGE(N)                                                                                                        \
    if (cur > o->servantCostumeCount - 2) {                                                                            \
        part = -1;                                                                                                     \
    } else {                                                                                                           \
        switch (o->servantCostumes[cur].costumeId) {                                                                   \
        case 14:                                                                                                       \
            bank = N;                                                                                                  \
            part = N << 16;                                                                                            \
            break;                                                                                                     \
        case 15:                                                                                                       \
            bank = N;                                                                                                  \
            part = (N << 16) + 1;                                                                                      \
            break;                                                                                                     \
        case 16:                                                                                                       \
            bank = N;                                                                                                  \
            part = (N << 16) + 2;                                                                                      \
            break;                                                                                                     \
        case 17:                                                                                                       \
            bank = N;                                                                                                  \
            part = (N << 16) + 3;                                                                                      \
            break;                                                                                                     \
        case 18:                                                                                                       \
            bank = N;                                                                                                  \
            part = (N << 16) + 4;                                                                                      \
            break;                                                                                                     \
        }                                                                                                              \
    }

static inline void PlacePopupAtCursor(MyRoom *myRoom, const MyRoomParam &params, Pos2W &pos)
{
    if (myRoom->glassPickerActive == 1) {
        pos.x += params.glassColumn * 145.0f;
        pos.y += params.glassRow * 21.0f;
        SetPos(&myRoom->popup, pos);
    } else if (myRoom->legPickerActive == 1) {
        pos.x += params.legColumn * 145.0f;
        pos.y += params.legRow * 21.0f;
        SetPos(&myRoom->popup, pos);
    } else {
        pos.y += params.cursor * 21.0f;
        SetPos(&myRoom->popup, pos);
    }
}

void MyRoom_Draw(MyRoom *o)
{
    MyRoomParam off = o->param;
    void *name = &o->state;
    if (!MyRoom_IsState((ScreenState *)name, MyRoom_UpdateOpen_method) &&
        !MyRoom_IsState((ScreenState *)name, MyRoom_UpdateSelect_method) &&
        !MyRoom_IsState((ScreenState *)name, MyRoom_StartOpen_method))
        return;
    int part = -1;
    int cur = off.cursor;
    int page = g_Save.servantId;
    int bank = -1;
    switch (page) {
    case 17:
        PAGE(666)
        break;
    case 18:
        PAGE(667)
        break;
    case 19:
        PAGE(668)
        break;
    case 20:
        if (cur > o->servantCostumeCount - 2) {
            part = -1;
        } else {
            switch (o->servantCostumes[cur].costumeId) {
            case 14:
                bank = 669;
                part = 669 << 16;
                break;
            case 16:
                bank = 669;
                part = (669 << 16) + 1;
                break;
            case 17:
                bank = 669;
                part = (669 << 16) + 2;
                break;
            case 18:
                bank = 669;
                part = (669 << 16) + 3;
                break;
            }
        }
        break;
    }
    if (!TexBank_Get(bank))
        part = -1;
    Layout_SetPartNamed(&o->background, g_MyRoomCharaPart, part);
    if (o->mode == 3)
        Layout_ShowPartNamed(&o->background, g_MyRoomCharaPart, 1);
    else
        Layout_ShowPartNamed(&o->background, g_MyRoomCharaPart, 0);
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)&o->background, Layout_FindPart((Layout *)&o->background, "cursor"), (Vec2 *)&pos);
    PlacePopupAtCursor(o, off, pos);
    LayoutColor color = Layout_GetPartColorNamed(&o->background, "cursor");
    SetAllPartColor(&o->popup, color);
    switch (o->mode) {
    case 0:
        MyRoom_DrawPage0(o);
        break;
    case 2:
        MyRoom_DrawPage2(o);
        break;
    case 3:
        MyRoom_DrawPage3(o);
        break;
    case 1:
        MyRoom_DrawPage1(o);
        break;
    case 4:
        MyRoom_DrawPage4(o);
        break;
    case 5:
        MyRoom_DrawPage5(o);
        break;
    case 7:
        MyRoom_DrawPage7(o);
        break;
    case 9:
        MyRoom_DrawPage9(o);
        break;
    case 6:
    case 8:
    case 10:
        MyRoom_DrawPage10(o);
        break;
    }
    Layout_ShowPartNamed(&o->background, "icon", o->iconVisible);
    if (o->viewerActive) {
        Layout_NegatePriorities(&o->background);
        Layout_Draw(&o->background);
        Layout_RestorePriorities(&o->background);
    } else {
        Layout_Draw(&o->background);
    }
    Layout_Draw(&o->main);
    MenuIndicator_Draw(&o->popup);
}

inline void ClearItem(MyRoomItem *item)
{
    item->name = 0;
    item->part = 0;
    item->part2 = 0;
    item->part3 = 0;
    item->textId = -1;
    item->helpTextId = -1;
    item->offsetY = 0.0f;
    item->costumeId = -1;
}

#define CLEAR_ITEMS(arr, n)                                                                                            \
    for (unsigned int i = 0; i < n; i++) {                                                                             \
        ClearItem(&(arr)[i]);                                                                                          \
    }

MyRoom *MyRoom_Ctor(MyRoom *myRoom)
{
    MyRoom *menu = myRoom;
    Task_Ctor((Task *)menu, 0);
    menu->vtable = MyRoom_vtable;
    Layout_Init(&menu->background);
    Layout_Init(&menu->main);
    void *p110 = &menu->state;
    MyRoomState_Ctor((StateOf<MyRoomParam> *)p110);
    Layout_Ctor(&menu->popup);
    FileBuf_Ctor((FileRef *)menu->file);
    menu->view = 0;
    menu->mode = 0;
    menu->page = 0;
    menu->pendingResult = -1;
    menu->result = -1;
    __vec_new(menu->topItems, 5, 0x20, MyRoomItem_Ctor);
    menu->topCount = 0;
    __vec_new(menu->playerCostumes, 6, 0x20, MyRoomItem_Ctor);
    menu->playerCostumeCount = 0;
    __vec_new(menu->servantCostumes, 6, 0x20, MyRoomItem_Ctor);
    menu->servantCostumeCount = 0;
    __vec_new(menu->items3, 2, 0x20, MyRoomItem_Ctor);
    menu->items3Count = 0;
    __vec_new(menu->maleItems, 6, 0x20, MyRoomItem_Ctor);
    menu->maleItemCount = 0;
    __vec_new(menu->femaleItems, 6, 0x20, MyRoomItem_Ctor);
    menu->femaleItemCount = 0;
    menu->changed = 0;
    menu->glassPickerActive = 0;
    menu->legPickerActive = 0;
    menu->viewerActive = 0;
    menu->ready = 0;
    menu->iconVisible = 1;
    CLEAR_ITEMS(menu->topItems, 5);
    CLEAR_ITEMS(menu->playerCostumes, 6);
    CLEAR_ITEMS(menu->servantCostumes, 6);
    CLEAR_ITEMS(menu->items3, 2);
    CLEAR_ITEMS(menu->maleItems, 6);
    CLEAR_ITEMS(menu->femaleItems, 6);
    for (unsigned int i = 0; i < 0xB; i++) {
        menu->params[i] = 0;
    }
    MyRoom_BuildTopItems(menu);
    MyRoom_BuildPlayerCostumes(menu);
    MyRoom_BuildServantCostumes(menu);
    MyRoom_BuildItems3(menu);
    MyRoom_BuildItemsMale(menu);
    MyRoom_BuildItemsFemale(menu);
    Task_AddChild((Task *)g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 2);
    MyRoom_SetState((ScreenState *)p110, MyRoom_LoadAssets2_method, 0);
    return menu;
}

inline void SetC(Layout *self, LayoutColor c)
{
    for (int i = 0; i < self->partCount; i++)
        Layout_OverridePartColor(self, i, c);
}

struct Obj {
    char p[0x80];

    Obj() { CharaViewer_Ctor((CharaViewer *)this); }

    static void *operator new(NewSize n) { return Mem_New(n); }
};

extern "C" {
void MyRoom_UpdateOpen(MyRoom *c)
{
    MyRoomParam info = c->param;
    switch (c->state.phase) {
    case 0: {
        Vec2A p;
        c->view = new Obj;
        Layout_Setup(&c->background, 0x442, 0x442, 0x299, 0, true);
        Layout_PlayMotion(&c->background, 0, 1, 0);
        NamedId t[5] = {{"tonedown", 0x134000C}, {"title02", 0x134000C}, {"list_add", 0x134000C}, {"help00", 0x1340011},
            {"chr_bg", 0x134000C}};
        for (int i = 0; i < sizeof(t) / sizeof(t[0]); i++)
            Layout_SetPartNamed(&c->background, t[i].name, t[i].id);
        Layout_SetPartNamed(&c->background, "list_nm04", 0x2990001);
        if (g_Save.playerId == 1) {
            Layout_SetPartSlotNamed(&c->background, "list_nm00", 0x2990019, 5);
            Layout_SetPartSlotNamed(&c->background, "list_nm01", 0x2990019, 3);
            Layout_SetPartSlotNamed(&c->background, "list_nm01", 0x2990019, 5);
            Layout_SetPartSlotNamed(&c->background, "list_nm02", 0x2990019, 4);
            Layout_SetPartSlotNamed(&c->background, "list_nm03", 0x2990019, 2);
            Layout_SetPartSlotNamed(&c->background, "list_nm04", 0x2990019, 3);
        }
        Layout_Setup(&c->main, 0x445, 0x442, 0x299, 0, true);
        switch (g_Save.servantId) {
        case CHARA_SABER:
            Layout_SetPartNamed(&c->main, "chara1", 0x299003C);
            Layout_SetPartNamed(&c->main, "chara2", 0x299003D);
            break;
        case CHARA_ARCHER:
            Layout_SetPartNamed(&c->main, "chara1", 0x2990038);
            Layout_SetPartNamed(&c->main, "chara2", 0x2990039);
            break;
        case CHARA_CASTER:
            Layout_SetPartNamed(&c->main, "chara1", 0x299003E);
            Layout_SetPartNamed(&c->main, "chara2", 0x299003F);
            break;
        case CHARA_GILGAMESH:
            Layout_SetPartNamed(&c->main, "chara1", 0x299003A);
            Layout_SetPartNamed(&c->main, "chara2", 0x299003B);
            break;
        }
        Layout_SetLayer(&c->main, 1);
        Layout_SetFlags(&c->main, g_LayoutHidden);
        MenuIndicator_Init(&c->popup);
        LayoutColor k;
        k.word = 0;
        SetC(&c->popup, k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets((Layout *)&c->popup, (const Vec2 *)&p);
        Layout_SetPriority(&c->popup, 0xE);
        MyRoom_SetPhase((MyRoom *)&c->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&c->background)) {
            c->ready = 1;
            MyRoom_SetState(&c->state, MyRoom_UpdateSelect_method, 0);
        }
        break;
    }
}
}

#define PLAY(m, r) Layout_PlayMotion(&room->background, m, 1, r)
#define STATE(n) MyRoom_SetPhase((MyRoom *)&room->state, n)
#define MOVE()                                                                                                         \
    int n = MyRoom_GetItemCount(room);                                                                                 \
    MyRoomParam t = room->param;                                                                                       \
    MenuInput_SelectUpDownWrap((Selection *)&t.cursor, n, 0);                                                          \
    MyRoom_SetParam(&room->state, (const MyRoomParam *)&t)
#define ENTER()                                                                                                        \
    room->mode = room->page;                                                                                           \
    MyRoomParam t = room->param;                                                                                       \
    t.cursor = t.nextCursor;                                                                                           \
    MyRoom_SetParam(&room->state, (const MyRoomParam *)&t);                                                            \
    room->result = room->pendingResult
#define DRESS()                                                                                                        \
    Actor_ApplyGlassColor(g_Save.glassColor, act);                                                                     \
    Actor_ApplyLegColor(g_Save.legColor, act)
#define SET2(k)                                                                                                        \
    g_Save.costumePart0 = k;                                                                                           \
    g_Save.costumePart1 = k;                                                                                           \
    if (act) {                                                                                                         \
        Actor_SetCostumeTextures(act, g_Save.costumePart0, g_Save.costumePart1);                                       \
        DRESS();                                                                                                       \
    }                                                                                                                  \
    Se_Play(0x2EC)
#define SET3(k)                                                                                                        \
    g_Save.costumePart0 = k;                                                                                           \
    g_Save.costumePart1 = k;                                                                                           \
    g_Save.costumePart2 = k;                                                                                           \
    if (act) {                                                                                                         \
        Actor_SetCostumeTextures3(act, g_Save.costumePart0, g_Save.costumePart1, g_Save.costumePart2);                 \
        DRESS();                                                                                                       \
    }                                                                                                                  \
    Se_Play(0x2EC)
#define COLOR(k)                                                                                                       \
    if (MyRoom_HasOtherCostume((MyRoom *)room)) {                                                                      \
        room->page = k;                                                                                                \
        PLAY(0x12, 0);                                                                                                 \
        STATE(0x18);                                                                                                   \
        room->pendingResult = 0x1F;                                                                                    \
        room->params[9] = t.cursor;                                                                                    \
        Se_Play(SE_CONFIRM);                                                                                           \
    } else {                                                                                                           \
        Se_Play(SE_REFUSED);                                                                                           \
    }

static inline void LoadChosenOutfit(MyRoom *room)
{
    if (Pak_IsIdle()) {
        const MyRoomParam &params = room->param;
        switch (room->playerCostumes[params.cursor].costumeId) {
        case 8:
            Player_LoadModel(0);
            break;
        case 9:
            Player_LoadModel(1);
            break;
        case 10:
            Player_LoadModel(2);
            break;
        case 11:
            Player_LoadModel(3);
            break;
        }
        int id = g_Save.playerId;
        if (id != -1) {
            Actor *act = Actor_FindById(id);
            if (act) {
                Actor_SetShapeEnabled(act, 0);
                DRESS();
            }
        }
        STATE(0);
    }
}

static inline void SelectTopItem(MyRoom *room, MyRoomParam &param)
{
    int cmd = room->topItems[param.cursor].costumeId;
    if (cmd == 0) {
        PLAY(5, 0);
        STATE(3);
    } else if (cmd == 1) {
        room->params[0] = param.cursor;
        room->page = 1;
        PLAY(1, 0);
        STATE(1);
        param.nextCursor = room->params[1];
        MyRoom_SetParam(&room->state, (const MyRoomParam *)&param);
    } else if (cmd == 2) {
        PLAY(5, 0);
        STATE(3);
    } else if (cmd == 4) {
        MyRoom_StartClose((Addr)room);
    } else if (cmd == 3) {
        PLAY(5, 0);
        STATE(5);
    }
    room->pendingResult = cmd;
    Se_Play(SE_CONFIRM);
}

static inline void SelectCostumeGroup(MyRoom *room, MyRoomParam &param)
{
    if (param.cursor == 0) {
        room->params[1] = param.cursor;
        room->page = 2;
        room->pendingResult = 5;
        PLAY(2, 0);
        STATE(1);
        param.nextCursor = room->params[2];
        MyRoom_SetParam(&room->state, (const MyRoomParam *)&param);
    } else if (param.cursor == 1) {
        room->params[1] = param.cursor;
        room->page = 3;
        room->pendingResult = 6;
        PLAY(2, 0);
        Layout_SetPartSlotNamed(&room->background, "list_nm04", 0x2990000, 2);
        STATE(1);
        param.nextCursor = room->params[3];
        MyRoom_SetParam(&room->state, (const MyRoomParam *)&param);
    } else if (param.cursor == 2) {
        MyRoom_BackToTop((MyRoom *)room);
    }
    Se_Play(SE_CONFIRM);
}

static inline void SelectAccessoryGroup(MyRoom *room, MyRoomParam &param, int cmd)
{
    if (cmd == 0x14) {
        room->page = 5;
        PLAY(0xC, 0);
        STATE(0xF);
        room->params[4] = param.cursor;
        param.nextCursor = room->params[5];
    } else if (cmd == 0x15) {
        room->page = 7;
        PLAY(0x10, 0);
        STATE(0x15);
        room->params[4] = param.cursor;
        param.nextCursor = room->params[7];
    } else if (cmd == 0x16) {
        room->page = 9;
        PLAY(0x10, 0);
        STATE(0x15);
        room->params[4] = param.cursor;
        param.nextCursor = room->params[9];
    }
}

static inline void OpenAccessoryPage(MyRoom *room, const MyRoomParam &param)
{
    if (MyRoom_HasAccessory((MyRoom *)room)) {
        room->page = 6;
        PLAY(0xE, 0);
        STATE(0x12);
        room->pendingResult = 0x19;
        room->params[5] = param.cursor;
        Se_Play(SE_CONFIRM);
    } else {
        Se_Play(SE_REFUSED);
    }
}

static inline void ChooseGlassColor(MyRoom *room)
{
    const MyRoomParam &param = room->param;
    int colorId = param.glassColumn * 6 + param.glassRow + 1;
    int changed = 0;
    Actor *player = Actor_FindById(g_Save.playerId);
    if (player && colorId != Actor_GetGlassColorId(player) && Actor_ApplyGlassColor(colorId, player)) {
        g_Save.glassColor = colorId;
        changed = 1;
    }
    if (changed)
        Se_Play(SE_CONFIRM);
}

static inline void ChooseLegColor(MyRoom *room)
{
    const MyRoomParam &param = room->param;
    int colorId = param.legColumn * 6 + param.legRow + 1;
    int changed = 0;
    Actor *player = Actor_FindById(g_Save.playerId);
    if (player && colorId != Actor_GetLegColorId(player) && Actor_ApplyLegColor(colorId, player)) {
        g_Save.legColor = colorId;
        changed = 1;
    }
    if (changed)
        Se_Play(SE_CONFIRM);
}

static inline void PutOnAccessory(MyRoom *room, const MyRoomParam &param)
{
    room->page = 5;
    g_Save.accessoryFlags |= 1;
    Actor *player = Actor_FindById(g_Save.playerId);
    if (player)
        Actor_SetAccessoryFlags(player, g_Save.accessoryFlags, g_Save.accessoryFlags2);
    room->pendingResult = 0x17;
    room->params[5] = param.cursor;
    Se_Play(0x18);
}

static inline void TakeOffAccessory(MyRoom *room, const MyRoomParam &param)
{
    room->page = 5;
    g_Save.accessoryFlags &= ~1;
    Actor *player = Actor_FindById(g_Save.playerId);
    if (player)
        Actor_SetAccessoryFlags(player, g_Save.accessoryFlags, g_Save.accessoryFlags2);
    room->pendingResult = 0x18;
    room->params[5] = param.cursor;
    Se_Play(0x18);
}

static inline void LeaveMyRoom(MyRoom *room, int result)
{
    if (result == 0x13) {
        MyRoom_OpenPage1Alt((MyRoom *)room);
    } else {
        room->changed = 1;
        PLAY(6, 0);
        STATE(7);
    }
    room->pendingResult = result;
    Se_Play(SE_CONFIRM);
}

extern "C" {
void MyRoom_UpdateSelect(MyRoom *room)
{
    room->result = -1;
    switch (room->state.phase) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            switch (room->mode) {
            case 0:
                MyRoom_StartClose((Addr)room);
                break;
            case 1:
                MyRoom_BackToTop((MyRoom *)room);
                break;
            case 2:
                MyRoom_OpenPage1((MyRoom *)room);
                break;
            case 3:
                MyRoom_OpenPage1Alt((MyRoom *)room);
                break;
            }
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoom_GetItemCount((MyRoom *)room);
            MyRoomParam t = room->param;
            switch (room->mode) {
            case 0: {
                SelectTopItem(room, t);
                break;
            }
            case 1:
                SelectCostumeGroup(room, t);
                break;
            case 2: {
                int cmd = room->playerCostumes[t.cursor].costumeId;
                if (MyRoom_IsPlayerCostume((MyRoom *)room, cmd)) {
                    Se_Play(SE_REFUSED);
                    return;
                }
                switch (cmd) {
                case 0xC: {
                    MyRoomParam u = room->param;
                    room->params[2] = u.cursor;
                    u.nextCursor = room->params[4];
                    MyRoom_SetParam(&room->state, (const MyRoomParam *)&u);
                    room->page = 4;
                    PLAY(0xA, 0);
                    STATE(0xC);
                    break;
                }
                case 0xD:
                    MyRoom_OpenPage1((MyRoom *)room);
                    break;
                default:
                    STATE(0xA);
                    break;
                }
                room->pendingResult = cmd;
                Se_Play(SE_CONFIRM);
                break;
            }
            case 3: {
                int cmd = room->servantCostumes[t.cursor].costumeId;
                if (MyRoom_IsServantCostume((MyRoom *)room, cmd)) {
                    Se_Play(SE_REFUSED);
                    return;
                }
                LeaveMyRoom(room, cmd);
                break;
            }
            }
        } else {
            MOVE();
        }
        break;
    case 1:
        if ((room->background.motion == 1 || room->background.motion == 2 || room->background.motion == 3 ||
                room->background.motion == 4) &&
            Layout_GetFrame(&room->background) == 5) {
            MyRoomParam t = room->param;
            t.cursor = t.nextCursor;
            MyRoom_SetParam(&room->state, (const MyRoomParam *)&t);
            room->mode = room->page;
            if (room->mode == 0)
                Layout_SetPartNamed(&room->background, "list_nm04", 0x2990001);
            room->result = room->pendingResult;
        }
        if (Layout_IsMotionStop(&room->background))
            STATE(0);
        break;
    case 2:
        if (Layout_IsMotionStop(&room->background))
            MyRoom_SetState((ScreenState *)&room->state, MyRoom_StartOpen_method, 0);
        break;
    case 3:
        if (Layout_IsMotionStop(&room->background)) {
            room->changed = 1;
            STATE(4);
            room->result = room->pendingResult;
        }
        break;
    case 4:
        if (!room->changed) {
            PLAY(0, 0);
            STATE(1);
        }
        break;
    case 5:
        Gallery_Open();
        STATE(6);
        break;
    case 6:
        if (Gallery_IsDone()) {
            PLAY(0, 0);
            STATE(1);
        }
        break;
    case 7:
        if (Layout_IsMotionStop(&room->background)) {
            room->result = room->pendingResult;
            STATE(8);
        }
        break;
    case 8:
        if (!room->changed) {
            PLAY(6, 1);
            STATE(9);
        }
        break;
    case 9:
        if (Layout_IsMotionStop(&room->background)) {
            room->pendingResult = -1;
            STATE(0);
        }
        break;
    case 10: {
        const MyRoomParam &t = room->param;
        switch (room->playerCostumes[t.cursor].costumeId) {
        case 8:
            if (NpcPack_Request(0))
                STATE(0xB);
            break;
        case 9:
            if (NpcPack_Request(1))
                STATE(0xB);
            break;
        case 10:
            if (NpcPack_Request(2))
                STATE(0xB);
            break;
        case 11:
            if (NpcPack_Request(3))
                STATE(0xB);
            break;
        }
        break;
    }
    case 11:
        LoadChosenOutfit(room);
        break;
    case 12:
        if (Layout_GetFrame(&room->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&room->background)) {
            MyRoom_SetViewerActive((MyRoom *)room, 1);
            STATE(0xD);
        }
        break;
    case 13:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_SetViewerActive((MyRoom *)room, 0);
            MyRoom_OpenPage2((MyRoom *)room);
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoom_GetItemCount((MyRoom *)room);
            MyRoomParam t = room->param;
            int cmd = room->items3[t.cursor].costumeId;
            SelectAccessoryGroup(room, t, cmd);
            MyRoom_SetParam(&room->state, (const MyRoomParam *)&t);
            room->pendingResult = cmd;
            Se_Play(SE_CONFIRM);
        } else {
            MOVE();
        }
        break;
    case 14:
        if (Layout_GetFrame(&room->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&room->background))
            STATE(0);
        break;
    case 15:
        if (Layout_GetFrame(&room->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&room->background))
            STATE(0x10);
        break;
    case 16:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_OpenPage4((MyRoom *)room);
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoom_GetItemCount((MyRoom *)room);
            MyRoomParam t = room->param;
            switch (t.cursor) {
            case 0: {
                PutOnAccessory(room, t);
                break;
            }
            case 1: {
                TakeOffAccessory(room, t);
                break;
            }
            case 2:
                OpenAccessoryPage(room, t);
                break;
            }
            MyRoom_SetParam(&room->state, (const MyRoomParam *)&t);
        } else {
            MOVE();
        }
        break;
    case 17:
        if (Layout_GetFrame(&room->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&room->background))
            STATE(0xD);
        break;
    case 18:
        if (Layout_GetFrame(&room->background) == 5) {
            room->mode = room->page;
            MyRoomParam t = room->param;
            MyRoom_SetParam(&room->state, (const MyRoomParam *)&t);
            room->result = room->pendingResult;
            room->glassPickerActive = 1;
        }
        if (Layout_IsMotionStop(&room->background))
            STATE(0x13);
        break;
    case 19:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_OpenPage5((MyRoom *)room);
        } else if (MenuInput_IsCirclePressed(-1)) {
            ChooseGlassColor(room);
        } else {
            int row = 1, col = 5;
            MyRoomParam t = room->param;
            MenuInput_SelectLeftRightRepeat(&t.glassColumn, row, 0, 1);
            MenuInput_SelectUpDownWrap((Selection *)&t.glassRow, col, 0);
            MyRoom_SetParam(&room->state, (const MyRoomParam *)&t);
        }
        break;
    case 20:
        if (Layout_GetFrame(&room->background) == 5) {
            ENTER();
            room->glassPickerActive = 0;
        }
        if (Layout_IsMotionStop(&room->background))
            STATE(0x10);
        break;
    case 21:
        if (Layout_GetFrame(&room->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&room->background))
            STATE(0x16);
        break;
    case 22:
        if (MenuInput_IsCrossPressed(1)) {
            switch (g_Save.playerId) {
            case 0:
                MyRoom_ReturnToPage4((MyRoom *)room);
                break;
            case 1:
                MyRoom_ReturnToPage4Alt((MyRoom *)room);
                break;
            }
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoomParam t = room->param;
            switch (g_Save.playerId) {
            case 0:
                if (MyRoom_IsPlayerItem((MyRoom *)room, room->maleItems[t.cursor].costumeId)) {
                    Se_Play(SE_REFUSED);
                    return;
                }
                break;
            case 1:
                if (MyRoom_IsPlayerItem((MyRoom *)room, room->femaleItems[t.cursor].costumeId)) {
                    Se_Play(SE_REFUSED);
                    return;
                }
                break;
            }
            MyRoom_GetItemCount((MyRoom *)room);
            Actor *act = Actor_FindById(g_Save.playerId);
            switch (g_Save.playerId) {
            case 0:
                switch (room->maleItems[t.cursor].costumeId) {
                case 0x1A:
                    SET2(0);
                    break;
                case 0x1B:
                    SET2(1);
                    break;
                case 0x1C:
                    SET2(2);
                    break;
                case 0x1D:
                    SET2(3);
                    break;
                case 0x1E:
                    SET2(4);
                    break;
                case 0x1F:
                    COLOR(8) break;
                }
                break;
            case 1:
                switch (room->femaleItems[t.cursor].costumeId) {
                case 0x20:
                    SET3(0);
                    break;
                case 0x21:
                    SET3(1);
                    break;
                case 0x22:
                    SET3(2);
                    break;
                case 0x23:
                    SET3(3);
                    break;
                case 0x24:
                    SET3(4);
                    break;
                case 0x25:
                    COLOR(0xA) break;
                }
                break;
            }
        } else {
            MOVE();
        }
        break;
    case 23:
        if (Layout_GetFrame(&room->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&room->background))
            STATE(0xD);
        break;
    case 24:
        if (Layout_GetFrame(&room->background) == 5) {
            room->mode = room->page;
            MyRoomParam t = room->param;
            MyRoom_SetParam(&room->state, &t);
            room->result = room->pendingResult;
            room->legPickerActive = 1;
        }
        if (Layout_IsMotionStop(&room->background))
            STATE(0x19);
        break;
    case 25:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_OpenCostumePage(room);
        } else if (MenuInput_IsCirclePressed(-1)) {
            ChooseLegColor(room);
        } else {
            int row = 1, col = 5;
            MyRoomParam t = room->param;
            MenuInput_SelectLeftRightRepeat(&t.legColumn, row, 0, 1);
            MenuInput_SelectUpDownWrap((Selection *)&t.legRow, col, 0);
            MyRoom_SetParam(&room->state, &t);
        }
        break;
    case 26:
        if (Layout_GetFrame(&room->background) == 5) {
            ENTER();
            room->legPickerActive = 0;
        }
        if (Layout_IsMotionStop(&room->background))
            STATE(0x16);
        break;
    }
}
}

static inline int CountPlayerRows(void)
{
    int count = 0;
    switch (g_Save.playerId) {
    case 0:
        count = MyRoom_CountCostumes(0);
        if (MyRoom_CountOwnedCostumes(0) | MyRoom_CountExtraItems(0)) {
            count++;
        }
        break;
    case 1:
        count = MyRoom_CountCostumes(1);
        if (MyRoom_CountOwnedCostumes(1) | MyRoom_CountExtraItems(1)) {
            count++;
        }
        break;
    default:
        break;
    }
    return count;
}

static inline int CountServantRows(void)
{
    int count = 0;
    switch (g_Save.servantId) {
    case CHARA_SABER:
        count = MyRoom_CountCostumes(CHARA_SABER);
        break;
    case CHARA_ARCHER:
        count = MyRoom_CountCostumes(CHARA_ARCHER);
        break;
    case CHARA_CASTER:
        count = MyRoom_CountCostumes(CHARA_CASTER);
        break;
    case CHARA_GILGAMESH:
        count = MyRoom_CountCostumes(CHARA_GILGAMESH);
        break;
    default:
        break;
    }
    return count;
}

int MyRoom_GetItemCount(MyRoom *myRoom)
{
    int count = 0;
    switch (myRoom->mode) {
    case 0:
        count = 1;
        if (MyRoom_HasFlag4A(myRoom)) {
            count++;
        }
        if (MyRoom_HasFlag4B(myRoom)) {
            count++;
        }
        if (MyRoom_HasFlag7D(myRoom)) {
            count++;
        }
        break;
    case 1:
        count = 2;
        break;
    case 2:
        count = CountPlayerRows();
        break;
    case 3:
        count = CountServantRows();
        break;
    case 4:
        count = 0;
        switch (g_Save.playerId) {
        case 0:
            if (MyRoom_CountOwnedCostumes(0)) {
                count++;
            }
            if (MyRoom_CountExtraItems(0)) {
                count++;
            }
            break;
        case 1:
            if (MyRoom_CountOwnedCostumes(1)) {
                count++;
            }
            if (MyRoom_CountExtraItems(1)) {
                count++;
            }
            break;
        }
        count--;
        break;
    case 5:
        count = 2;
        break;
    case 6:
        count = 11;
        break;
    case 7:
        count = myRoom->maleItemCount - 1;
        break;
    case 8:
        count = 11;
        break;
    case 9:
        count = myRoom->femaleItemCount - 1;
        break;
    case 10:
        count = 11;
        break;
    }
    if (count < 0) {
        count = 0;
    }
    return count;
}

#define SET_ROW(item, row, text, help, id)                                                                             \
    item.textId = text;                                                                                                \
    item.helpTextId = help;                                                                                            \
    item.name = g_MyRoomFontParts[row];                                                                                \
    item.part = g_MyRoomRows[row].part;                                                                                \
    item.part2 = g_MyRoomRows[row].part2;                                                                              \
    item.part3 = g_MyRoomRows[row].part3;                                                                              \
    item.offsetY = y;                                                                                                  \
    item.costumeId = id

void MyRoom_BuildTopItems(MyRoom *myRoom)
{
    float y;
    int count;
    unsigned char flag;
    if (myRoom->topCount > 0)
        return;
    y = 0.0f;
    count = 0;
    SET_ROW(myRoom->topItems[count], 0, 0, 0x3E8, 0);
    count++;
    if (MyRoom_HasFlag4A(myRoom)) {
        SET_ROW(myRoom->topItems[count], 1, 1, 0x3E9, 1);
        count++;
    } else {
        y -= 21.0f;
    }
    if (MyRoom_HasFlag4B(myRoom)) {
        SET_ROW(myRoom->topItems[count], 2, 2, 0x3EA, 2);
        count++;
    } else {
        y -= 21.0f;
    }
    if (MyRoom_HasFlag7D(myRoom)) {
        SET_ROW(myRoom->topItems[count], 3, 3, 0x3EB, 3);
        count++;
    } else {
        y -= 21.0f;
    }
    flag = 0;
    if (Flag_Get(0x2A) || Flag_Get(0x3A9)) {
        flag = 1;
    }
    int usesOther = flag & 0xFF;
    SET_ROW(myRoom->topItems[count], 4, usesOther ? 5 : 4, usesOther ? 0x3ED : 0x3EC, 4);
    count++;
    myRoom->topCount = count;
}

static inline void AddOutfitEntry(MyRoom *myRoom, int &textId, int &helpTextId, float &y, int &count)
{
    if (MyRoom_CountOwnedCostumes(g_Save.playerId) > 0) {
        SET_ROW(myRoom->playerCostumes[count], 4, textId, helpTextId, 0xC);
        count++;
    } else {
        y -= 21.0f;
    }
    textId++;
    helpTextId++;
}

static inline void AddFirstPlayerCostume(
    MyRoom *myRoom, const int &kind, const int &textId, const int &helpTextId, float &y, int &count)
{
    if (Item_IsOwned(kind, 0)) {
        SET_ROW(myRoom->playerCostumes[count], 0, textId, helpTextId, 8);
        count++;
    } else {
        y -= 21.0f;
    }
}

void MyRoom_BuildPlayerCostumes(MyRoom *myRoom)
{
    int kind, textId, helpTextId;
    float y;
    int count;
    if (myRoom->playerCostumeCount > 0)
        return;
    kind = -1;
    textId = -1;
    helpTextId = -1;
    switch (g_Save.playerId) {
    case 0:
        kind = 0x19;
        textId = 0x14;
        helpTextId = 0x3FC;
        break;
    case 1:
        kind = 0x1A;
        textId = 0x1A;
        helpTextId = 0x402;
        break;
    }
    y = 0.0f;
    count = 0;
    AddFirstPlayerCostume(myRoom, kind, textId, helpTextId, y, count);
    textId++;
    helpTextId++;
    if (Item_IsOwned(kind, 1)) {
        SET_ROW(myRoom->playerCostumes[count], 1, textId, helpTextId, 9);
        count++;
    } else {
        y -= 21.0f;
    }
    textId++;
    helpTextId++;
    if (Item_IsOwned(kind, 2)) {
        SET_ROW(myRoom->playerCostumes[count], 2, textId, helpTextId, 0xA);
        count++;
    } else {
        y -= 21.0f;
    }
    textId++;
    helpTextId++;
    if (Item_IsOwned(kind, 3)) {
        SET_ROW(myRoom->playerCostumes[count], 3, textId, helpTextId, 0xB);
        count++;
    } else {
        y -= 21.0f;
    }
    textId++;
    helpTextId++;
    switch (g_Save.playerId) {
    case 0:
        AddOutfitEntry(myRoom, textId, helpTextId, y, count);
        break;
    case 1:
        AddOutfitEntry(myRoom, textId, helpTextId, y, count);
        break;
    }
    SET_ROW(myRoom->playerCostumes[count], 5, textId, helpTextId, 0xD);
    count++;
    myRoom->playerCostumeCount = count;
}

static inline void AddFirstServantCostume(MyRoom *myRoom, int kind, int textId, int helpTextId, float &y, int &count)
{
    if (Item_IsOwned(kind, 0)) {
        SET_ROW(myRoom->servantCostumes[count], 0, textId, helpTextId, 0xE);
        count++;
    } else {
        y -= 21.0f;
    }
}

static inline void AddSecondServantCostume(MyRoom *myRoom, int kind, int textId, int helpTextId, float &y, int &count)
{
    if (Item_IsOwned(kind, 1) && g_Save.servantId != CHARA_GILGAMESH) {
        SET_ROW(myRoom->servantCostumes[count], 1, textId, helpTextId, 0xF);
        count++;
    } else {
        y -= 21.0f;
    }
}

void MyRoom_BuildServantCostumes(MyRoom *myRoom)
{
    int kind, textId, helpTextId;
    float y;
    int count;
    if (myRoom->servantCostumeCount > 0)
        return;
    kind = -1;
    textId = -1;
    helpTextId = -1;
    switch (g_Save.servantId) {
    case CHARA_SABER:
        kind = 0x15;
        textId = 0x28;
        helpTextId = 0x410;
        break;
    case CHARA_ARCHER:
        kind = 0x16;
        textId = 0x2E;
        helpTextId = 0x416;
        break;
    case CHARA_CASTER:
        kind = 0x17;
        textId = 0x34;
        helpTextId = 0x41C;
        break;
    case CHARA_GILGAMESH:
        kind = 0x18;
        textId = 0x3A;
        helpTextId = 0x422;
        break;
    }
    y = 0.0f;
    count = 0;
    AddFirstServantCostume(myRoom, kind, textId, helpTextId, y, count);
    textId++;
    helpTextId++;
    AddSecondServantCostume(myRoom, kind, textId, helpTextId, y, count);
    textId++;
    helpTextId++;
    if (Item_IsOwned(kind, 2)) {
        SET_ROW(myRoom->servantCostumes[count], 2, textId, helpTextId, 0x10);
        count++;
    } else {
        y -= 21.0f;
    }
    textId++;
    helpTextId++;
    if (Item_IsOwned(kind, 3)) {
        SET_ROW(myRoom->servantCostumes[count], 3, textId, helpTextId, 0x11);
        count++;
    } else {
        y -= 21.0f;
    }
    textId++;
    helpTextId++;
    if (Item_IsOwned(kind, 4)) {
        SET_ROW(myRoom->servantCostumes[count], 4, textId, helpTextId, 0x12);
        count++;
    } else {
        y -= 21.0f;
    }
    textId++;
    helpTextId++;
    SET_ROW(myRoom->servantCostumes[count], 5, textId, helpTextId, 0x13);
    count++;
    myRoom->servantCostumeCount = count;
}

void MyRoom_BuildItems3(MyRoom *myRoom)
{
    float y;
    int count;
    if (myRoom->items3Count > 0)
        return;
    y = 0.0f;
    count = 0;
    switch (g_Save.playerId) {
    case 0:
        if (MyRoom_CountExtraItems(0)) {
            SET_ROW(myRoom->items3[0], 0, 0x46, 0x42E, 0x14);
            count = 1;
        } else {
            y -= 21.0f;
        }
        if (MyRoom_CountOwnedCostumes(0)) {
            SET_ROW(myRoom->items3[count], 1, 0x47, 0x42F, 0x15);
            count++;
        }
        break;
    case 1:
        if (MyRoom_CountExtraItems(1)) {
            SET_ROW(myRoom->items3[0], 0, 0x46, 0x42E, 0x14);
            count = 1;
        } else {
            y -= 21.0f;
        }
        if (MyRoom_CountOwnedCostumes(1)) {
            SET_ROW(myRoom->items3[count], 1, 0x48, 0x430, 0x16);
            count++;
        }
        break;
    }
    myRoom->items3Count = count;
}

void MyRoom_BuildItemsMale(MyRoom *myRoom)
{
    int count;
    float y;
    int textId, helpTextId;
    if (myRoom->maleItemCount > 0)
        return;
    y = 0.0f;
    count = 0;
    textId = 0x5A;
    helpTextId = 0x442;
    if (g_Save.playerId == 0) {
        if (Item_IsOwned(0x1D, 0)) {
            SET_ROW(myRoom->maleItems[count], 0, textId, helpTextId, 0x1A);
            count++;
        } else {
            y -= 21.0f;
        }
        textId++;
        helpTextId++;
        if (Item_IsOwned(0x1D, 1)) {
            SET_ROW(myRoom->maleItems[count], 1, textId, helpTextId, 0x1B);
            count++;
        } else {
            y -= 21.0f;
        }
        textId++;
        helpTextId++;
        if (Item_IsOwned(0x1D, 2)) {
            SET_ROW(myRoom->maleItems[count], 2, textId, helpTextId, 0x1C);
            count++;
        } else {
            y -= 21.0f;
        }
        textId++;
        helpTextId++;
        if (Item_IsOwned(0x1D, 3)) {
            SET_ROW(myRoom->maleItems[count], 3, textId, helpTextId, 0x1D);
            count++;
        } else {
            y -= 21.0f;
        }
        textId++;
        helpTextId++;
        if (Item_IsOwned(0x1D, 4)) {
            SET_ROW(myRoom->maleItems[count], 4, textId, helpTextId, 0x1E);
            count++;
        } else {
            y -= 21.0f;
        }
    }
    SET_ROW(myRoom->maleItems[count], 5, 0x5F, 0x447, 0x1F);
    myRoom->maleItemCount = count + 1;
}

void MyRoom_BuildItemsFemale(MyRoom *myRoom)
{
    int count;
    float y;
    int textId, helpTextId;
    if (myRoom->femaleItemCount > 0)
        return;
    y = 0.0f;
    count = 0;
    textId = 0x64;
    helpTextId = 0x44C;
    if (g_Save.playerId == 1) {
        if (Item_IsOwned(0x1E, 0)) {
            SET_ROW(myRoom->femaleItems[count], 0, textId, helpTextId, 0x20);
            count++;
        } else {
            y -= 21.0f;
        }
        textId++;
        helpTextId++;
        if (Item_IsOwned(0x1E, 1)) {
            SET_ROW(myRoom->femaleItems[count], 1, textId, helpTextId, 0x21);
            count++;
        } else {
            y -= 21.0f;
        }
        textId++;
        helpTextId++;
        if (Item_IsOwned(0x1E, 2)) {
            SET_ROW(myRoom->femaleItems[count], 2, textId, helpTextId, 0x22);
            count++;
        } else {
            y -= 21.0f;
        }
        textId++;
        helpTextId++;
        if (Item_IsOwned(0x1E, 3)) {
            SET_ROW(myRoom->femaleItems[count], 3, textId, helpTextId, 0x23);
            count++;
        } else {
            y -= 21.0f;
        }
        textId++;
        helpTextId++;
        if (Item_IsOwned(0x1E, 4)) {
            SET_ROW(myRoom->femaleItems[count], 4, textId, helpTextId, 0x24);
            count++;
        } else {
            y -= 21.0f;
        }
        textId++;
        helpTextId++;
    }
    SET_ROW(myRoom->femaleItems[count], 5, textId, helpTextId, 0x25);
    myRoom->femaleItemCount = count + 1;
}

struct Cur {
    int cursor, nextCursor, glassColumn, glassRow, legColumn, legRow;
};

void MyRoom_DrawPage10(MyRoom *myRoom)
{
    Cur *cursor = ((Cur *)&myRoom->param);
    for (unsigned i = 0; i < 12; i++) {
        const char *text = (const char *)Chunk_Find((int *)&myRoom->file, i + 110);
        if (text) {
            Vec2Zero pos;
            LayoutColor color;
            Layout_GetPartPos(
                &myRoom->background, Layout_FindPart(&myRoom->background, g_MyRoomPickerFontParts[i]), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            color = Layout_GetPartColorNamed(&myRoom->background, g_MyRoomPickerFontParts[i]);
            int selected = 0;
            if (myRoom->glassPickerActive)
                selected = cursor->glassColumn * 6 + cursor->glassRow;
            else if (myRoom->legPickerActive)
                selected = cursor->legColumn * 6 + cursor->legRow;
            bool isWorn = false;
            Addr player = (Addr)Actor_FindById(g_Save.playerId);
            if (player) {
                switch (myRoom->mode) {
                case 6:
                    if (i + 1 == Actor_GetGlassColorId((Actor *)player))
                        isWorn = true;
                    break;
                case 10:
                case 8:
                    if (i + 1 == Actor_GetLegColorId((Actor *)player))
                        isWorn = true;
                    break;
                }
            }
            if (isWorn) {
                GREY_OUT(color);
            } else if (i == selected) {
                HIGHLIGHT(color);
                MyRoom_HighlightPart(myRoom, (const char *)AS_POINTER(g_MyRoomPickerColorParts[i]), false);
            }
            if (i == selected) {
                DRAW_HELP((int *)&myRoom->file, i + 1110);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                text, color.word, 0x10, 3);
        }
    }
}

void MyRoom_InitGlobal(void)
{
    g_MyRoomPos.data = 0;
    g_MyRoomPos.size = 0;
    g_MyRoomTextSize.x = g_DefaultTextSize;
    g_MyRoomTextSize.y = g_DefaultTextSize;
}

extern "C" {
StateOf<MyRoomParam> *MyRoomState_Ctor(StateOf<MyRoomParam> *owner)
{
    owner->state.current = MyRoom_NoState_method;
    owner->state.previous = MyRoom_NoState_method;
    owner->state.phase = 0;
    owner->params.cursor = 0;
    owner->params.nextCursor = 0;
    owner->params.glassColumn = 0;
    owner->params.glassRow = 0;
    owner->params.legColumn = 0;
    owner->params.legRow = 0;
    owner->params.finished = 0;
    return owner;
}
}

void MyRoomState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void MyRoom_CallState(const void *state, void *room)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)room), state);
}

void MyRoom_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

void MyRoom_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    MyRoom_SetStateRef(state, &copy, force);
}

void MyRoom_SetPhase(MyRoom *myRoom, int x)
{
    myRoom->phase = x;
}

inline bool operator==(const MyRoomParam &a, const MyRoomParam &b)
{
    return a.cursor == b.cursor && a.nextCursor == b.nextCursor && a.glassColumn == b.glassColumn &&
           a.glassRow == b.glassRow && a.legColumn == b.legColumn && a.legRow == b.legRow && a.finished == b.finished;
}

inline bool operator!=(const MyRoomParam &a, const MyRoomParam &b)
{
    return !(a == b);
}

void MyRoom_SetParam(void *state, const MyRoomParam *param)
{
    if (*param != ((StateOf<MyRoomParam> *)state)->params) {
        MyRoomParam *current = &((StateOf<MyRoomParam> *)state)->params;
        *current = *param;
    }
}

bool MyRoom_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool MyRoom_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return MyRoom_StateRefEquals(state, &copy);
}

void MyRoomTask_Dtor(MyRoom *room, int flags)
{
    if (room) {
        room->vtable = MyRoom_vtable;
        FileBuf_Dtor((Addr)&room->file, 2);
        Layout_Dtor(&room->popup, 2);
        MyRoomState_Dtor(&room->state, 2);
        Layout_Delete(&room->main, 2);
        Layout_Delete(&room->background, 2);
        Task_Dtor((Task *)room, 0);
        if (flags & 1)
            Mem_Free(room);
    }
}

void *MyRoomItem_Ctor(MyRoomItem *item)
{
    item->name = 0;
    item->part = 0;
    item->part2 = 0;
    item->part3 = 0;
    item->textId = -1;
    item->helpTextId = -1;
    item->offsetY = 0.0f;
    item->costumeId = -1;
    return item;
}

struct Vec2WAView : Vec2WA {
    Vec2WAView() {}

    Vec2WAView(float a, float b)
    {
        x = a;
        y = b;
    }
};

inline void HideAll(MyRoom *myRoom)
{
    for (unsigned int i = 0; i < 6; i++) {
        Layout_ShowPartNamed(&myRoom->background, (g_MyRoomRows)[i].part, 0);
        Layout_ShowPartNamed(&myRoom->background, (g_MyRoomRows)[i].part2, 0);
        Layout_ShowPartNamed(&myRoom->background, (g_MyRoomRows)[i].part3, 0);
    }
}

inline void ShowItems(MyRoom *myRoom, MyRoomItem *items, const int &count)
{
    MyRoomItem *item = items;
    for (int i = 0; i < count; i++) {
        MyRoomItem *it = &item[i];
        Vec2WAView p(0.0f, it->offsetY);
        Layout_ShowPartNamed(&myRoom->background, it->part, 1);
        Layout_SetPartOffsetNamed(&myRoom->background, it->part, (const Vec2 *)&p);
        Layout_ShowPartNamed(&myRoom->background, it->part2, 1);
        Layout_SetPartOffsetNamed(&myRoom->background, it->part2, (const Vec2 *)&p);
        Layout_ShowPartNamed(&myRoom->background, it->part3, 1);
        Layout_SetPartOffsetNamed(&myRoom->background, it->part3, (const Vec2 *)&p);
    }
}

void MyRoom_Update(MyRoom *myRoom)
{
    if (!Backlog_IsOpen())
        MyRoom_CallState(&myRoom->state, myRoom);
    MyRoomParam off = myRoom->param;
    if (MyRoom_IsState(&myRoom->state, MyRoom_UpdateOpen_method) ||
        MyRoom_IsState(&myRoom->state, MyRoom_UpdateSelect_method) ||
        MyRoom_IsState(&myRoom->state, MyRoom_StartOpen_method)) {
        if (myRoom->glassPickerActive == 1) {
            Vec2WAView p(off.glassColumn * 145.0f, off.glassRow * 21.0f);
            Layout_SetPartOffsetNamed(&myRoom->background, "list_add", (const Vec2 *)&p);
        } else if (myRoom->legPickerActive == 1) {
            Vec2WAView p(off.legColumn * 145.0f, off.legRow * 21.0f);
            Layout_SetPartOffsetNamed(&myRoom->background, "list_add", (const Vec2 *)&p);
        } else {
            Vec2WAView p(0.0f, off.cursor * 21.0f);
            Layout_SetPartOffsetNamed(&myRoom->background, "list_add", (const Vec2 *)&p);
        }
        for (unsigned int i = 0; i < 6; i++) {
            Layout_ShowPartNamed(&myRoom->background, (g_MyRoomRows)[i].part, 1);
            Layout_ResetPartOffsetNamed(&myRoom->background, (g_MyRoomRows)[i].part);
            Layout_ShowPartNamed(&myRoom->background, (g_MyRoomRows)[i].part2, 1);
            Layout_ResetPartOffsetNamed(&myRoom->background, (g_MyRoomRows)[i].part2);
            Layout_ShowPartNamed(&myRoom->background, (g_MyRoomRows)[i].part3, 1);
            Layout_ResetPartOffsetNamed(&myRoom->background, (g_MyRoomRows)[i].part3);
        }
        switch (myRoom->mode) {
        case 0:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->topItems, myRoom->topCount);
            break;
        case 2:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->playerCostumes, myRoom->playerCostumeCount);
            break;
        case 3:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->servantCostumes, myRoom->servantCostumeCount);
            break;
        case 4:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->items3, myRoom->items3Count);
            break;
        case 7:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->maleItems, myRoom->maleItemCount);
            break;
        case 9:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->femaleItems, myRoom->femaleItemCount);
            break;
        }
    }
    Layout_Update(&myRoom->background);
    Layout_Update(&myRoom->main);
    MenuIndicator_Update(&myRoom->popup);
    if (off.finished == 1)
        MyRoom_Detach();
}
