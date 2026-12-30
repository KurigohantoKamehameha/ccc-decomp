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
extern const char *g_MyRoomCharaPart;
extern StateOf<MyRoomParam> *MyRoomState_Ctor(StateOf<MyRoomParam> *s);
extern const char *g_MyRoomPickerFontParts[12];
extern int g_MyRoomPickerColorParts[12];
extern struct Vec2 g_MyRoomTextSize;
extern const ScreenStateFunc MyRoom_CommitParam_method, MyRoom_LoadAssets2_method, MyRoom_UpdateSelect_method,
    MyRoom_StartOpen_method;
extern ScreenStateFunc MyRoom_NoState_method;
}

int MyRoom_CountCostumes(int mode)
{
    int count = 0;
    int total = Item_CountOwnedInCategory(2);
    int index = 0;
    int itemMetadata;
    for (; index < total; ++index) {
        itemMetadata = 0;
        int *item = (int *)Item_GetOwnedInCategory(index, 2, &itemMetadata);
        if (!item)
            continue;
        if (mode == 0 || mode == 1) {
            if (Item_IsPlayerCostume(item[0], item[1], mode))
                ++count;
        } else if (mode == 0x11 || mode == 0x12 || mode == 0x13 || mode == 0x14) {
            if (Item_IsServantCostume(item[0], item[1], mode))
                ++count;
        }
    }
    return count;
}

struct Item {
    int kind;
    int id;
};

int MyRoom_CountExtraItems(int mode)
{
    int n = 0;
    int count = Item_CountOwnedInCategory(2);
    for (int i = 0; i < count; i++) {
        int extra = 0;
        Item *item = (Item *)Item_GetOwnedInCategory(i, 2, &extra);
        if (!item)
            continue;
        if (mode == 0) {
            if (Item_IsRoomExtra(item->kind, item->id, 0))
                n++;
        } else if (mode == 1) {
            if (Item_IsRoomExtra(item->kind, item->id, 1))
                n++;
        }
    }
    return n;
}

int MyRoom_CountOwnedCostumes(int mode)
{
    int count = 0;
    int total = Item_CountOwnedInCategory(2);
    int i = 0;
    int extra;

    for (; i < total; ++i) {
        extra = 0;
        int *item = (int *)Item_GetOwnedInCategory(i, 2, &extra);
        if (!item)
            continue;
        if (mode == 0) {
            if (Item_IsRoomCostume(item[0], item[1], 0))
                ++count;
            else if (Item_IsRoomExtra(item[0], item[1], 0))
                ++count;
        } else if (mode == 1) {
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

int MyRoom_Get(void)
{
    return (int)g_MyRoom;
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

void MyRoom_SetIconVisible(MyRoom *myRoom, bool x)
{
    myRoom->iconVisible = x;
}

void MyRoom_PlayMotion(MyRoom *myRoom, int id, bool rev, bool loop)
{
    int on = 0;
    switch (id) {
    case 7:
    case 9:
        Se_Play(0x21A);
    case 8:
        on = 1;
        break;
    }
    if (on) {
        Layout_ClearFlags(&myRoom->main, g_LayoutHidden);
        if (rev)
            Layout_TryPlayMotion(&myRoom->main, id, 1, loop);
        else
            Layout_PlayMotion(&myRoom->main, id, 1, loop);
        Layout_Update(&myRoom->main);
    } else {
        Layout_SetFlags(&myRoom->main, g_LayoutHidden);
        if (rev)
            Layout_TryPlayMotion(&myRoom->background, id, 1, loop);
        else
            Layout_PlayMotion(&myRoom->background, id, 1, loop);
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
    int id;
    if (g_Save.servantId == CHARA_SABER)
        id = 0x29A;
    else if (g_Save.servantId == CHARA_ARCHER)
        id = 0x29B;
    else if (g_Save.servantId == CHARA_CASTER)
        id = 0x29C;
    else
        id = 0x29D;
    TexBank_Free(id);
}

void MyRoom_LoadAssets2(MyRoom *myRoom)
{
    switch (myRoom->state.phase) {
    case 0:
        g_MyRoomPos.data = 0;
        g_MyRoomPos.size = 0;
        if (MyRoom_LoadAssets(myRoom) == 0) {
            MyRoom_SetState((ScreenState *)&myRoom->state, MyRoom_Unload_method, 0);
            return;
        }
        if (LayoutRes_Load("interface/myroom/myroom_all.dat", 0x442, 1) == 0 ||
            LayoutRes_Load("interface/myroom/myroom_curtain.dat", 0x445, 1) == 0 ||
            ResTable_Add("interface/myroom/myroom_mot.mob", 0x442) == 0 ||
            TexBank_Load("interface/myroom/myroom.txb", 0x299, 0) == 0) {
            MyRoom_SetState((ScreenState *)&myRoom->state, MyRoom_Unload_method, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x442) != 0 && LayoutRes_CenterScripts(0x445) != 0) {
            Sound_LoadBank((Sound *)g_Sound, 4);
            Sound_LoadBank((Sound *)g_Sound, 0x58);
            MyRoom_SetPhase((MyRoom *)&myRoom->state, 1);
            break;
        }
        MyRoom_SetState((ScreenState *)&myRoom->state, MyRoom_Unload_method, 0);
        return;
    case 1:
        if (FileRef_Load((int)"interface/myroom/msg.bin", (FileRef *)&g_MyRoomPos.data, (int)&g_MyRoomPos.size) == 0) {
            MyRoom_SetState((ScreenState *)&myRoom->state, MyRoom_Unload_method, 0);
            break;
        }
        FileRef_Set((PopupDialog *)myRoom->file, (int)g_MyRoomPos.data, g_MyRoomPos.size);
        MyRoom_SetState((ScreenState *)&myRoom->state, MyRoom_UpdateOpen_method, 0);
        return;
    }
}

void MyRoom_StartOpen(MyRoom *myRoom)
{
    if (myRoom->state.phase == 0)
        MyRoom_SetState((ScreenState *)&myRoom->state, MyRoom_Unload_method, 0);
}

struct B {
    char pad[0x34];
    char done;
    char pad35[0x44 - 0x35];
    virtual ~B();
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
    Sound_FreeBank((Sound *)g_Sound, 4);
    Sound_FreeBank((Sound *)g_Sound, 0x58);
    MyRoom_FreeTexBank(myRoom);
    TexBank_Free(0x299);
    ResTable_Remove(0x442);
    LayoutRes_Unload(0x445);
    LayoutRes_Unload(0x442);
    MyRoom_SetState((ScreenState *)&myRoom->state, MyRoom_CommitParam_method, 0);
}

void MyRoom_CommitParam(MyRoom *myRoom)
{
    struct MyRoomParam p;
    p.cursor = myRoom->param.cursor;
    p.nextCursor = myRoom->param.nextCursor;
    p.glassColumn = myRoom->param.glassColumn;
    p.glassRow = myRoom->param.glassRow;
    p.legColumn = myRoom->param.legColumn;
    p.legRow = myRoom->param.legRow;
    p.finished = 1;
    MyRoom_SetParam(&myRoom->state, (const MyRoomParam *)&p);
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

void MyRoom_StartClose(int p0)
{
    Layout_PlayMotion((Layout *)(p0 + 80), 0x5, 0x1, 0);
    MyRoom_SetPhase((MyRoom *)(p0 + 272), 0x2);
}

void MyRoom_BackToTop(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param.cursor;
    r.glassColumn = myRoom->param.glassColumn;
    r.glassRow = myRoom->param.glassRow;
    r.legColumn = myRoom->param.legColumn;
    r.legRow = myRoom->param.legRow;
    r.finished = myRoom->param.finished;
    r.nextCursor = myRoom->params[0];
    MyRoom_SetParam(&myRoom->state, &r);
    myRoom->page = 0;
    myRoom->pendingResult = 7;
    Layout_PlayMotion(&myRoom->background, 4, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 1);
}

void MyRoom_OpenPage1(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param.cursor;
    r.glassColumn = myRoom->param.glassColumn;
    r.glassRow = myRoom->param.glassRow;
    r.legColumn = myRoom->param.legColumn;
    r.legRow = myRoom->param.legRow;
    r.finished = myRoom->param.finished;
    r.nextCursor = myRoom->params[1];
    MyRoom_SetParam(&myRoom->state, &r);
    myRoom->page = 1;
    Layout_PlayMotion(&myRoom->background, 3, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 1);
}

void MyRoom_OpenPage1Alt(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param.cursor;
    r.glassColumn = myRoom->param.glassColumn;
    r.glassRow = myRoom->param.glassRow;
    r.legColumn = myRoom->param.legColumn;
    r.legRow = myRoom->param.legRow;
    r.finished = myRoom->param.finished;
    r.nextCursor = myRoom->params[1];
    MyRoom_SetParam(&myRoom->state, &r);
    myRoom->page = 1;
    Layout_PlayMotion(&myRoom->background, 3, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 1);
}

void MyRoom_OpenPage2(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param.cursor;
    r.glassColumn = myRoom->param.glassColumn;
    r.glassRow = myRoom->param.glassRow;
    r.legColumn = myRoom->param.legColumn;
    r.legRow = myRoom->param.legRow;
    r.finished = myRoom->param.finished;
    r.nextCursor = myRoom->params[2];
    MyRoom_SetParam(&myRoom->state, (const MyRoomParam *)&r);
    myRoom->page = 2;
    Layout_PlayMotion(&myRoom->background, 11, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 14);
}

void MyRoom_OpenPage4(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param.cursor;
    r.glassColumn = myRoom->param.glassColumn;
    r.glassRow = myRoom->param.glassRow;
    r.legColumn = myRoom->param.legColumn;
    r.legRow = myRoom->param.legRow;
    r.finished = myRoom->param.finished;
    r.nextCursor = myRoom->params[4];
    MyRoom_SetParam(&myRoom->state, (const MyRoomParam *)&r);
    myRoom->page = 4;
    Layout_PlayMotion(&myRoom->background, 13, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 17);
}

void MyRoom_OpenPage5(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param.cursor;
    r.glassColumn = myRoom->param.glassColumn;
    r.glassRow = myRoom->param.glassRow;
    r.legColumn = myRoom->param.legColumn;
    r.legRow = myRoom->param.legRow;
    r.finished = myRoom->param.finished;
    r.nextCursor = myRoom->params[5];
    MyRoom_SetParam(&myRoom->state, (const MyRoomParam *)&r);
    myRoom->page = 5;
    Layout_PlayMotion(&myRoom->background, 15, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 20);
}

void MyRoom_ReturnToPage4(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param.cursor;
    r.glassColumn = myRoom->param.glassColumn;
    r.glassRow = myRoom->param.glassRow;
    r.legColumn = myRoom->param.legColumn;
    r.legRow = myRoom->param.legRow;
    r.finished = myRoom->param.finished;
    r.nextCursor = myRoom->params[4];
    MyRoom_SetParam(&myRoom->state, (const MyRoomParam *)&r);
    myRoom->page = 4;
    Layout_PlayMotion(&myRoom->background, 17, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 23);
}

void MyRoom_ReturnToPage4Alt(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param.cursor;
    r.glassColumn = myRoom->param.glassColumn;
    r.glassRow = myRoom->param.glassRow;
    r.legColumn = myRoom->param.legColumn;
    r.legRow = myRoom->param.legRow;
    r.finished = myRoom->param.finished;
    r.nextCursor = myRoom->params[4];
    MyRoom_SetParam(&myRoom->state, (const MyRoomParam *)&r);
    myRoom->page = 4;
    Layout_PlayMotion(&myRoom->background, 17, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 23);
}

void MyRoom_OpenCostumePage(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param.cursor;
    r.nextCursor = myRoom->param.nextCursor;
    r.glassColumn = myRoom->param.glassColumn;
    r.glassRow = myRoom->param.glassRow;
    r.legColumn = myRoom->param.legColumn;
    r.legRow = myRoom->param.legRow;
    r.finished = myRoom->param.finished;
    switch (g_Save.playerId) {
    case 0:
        r.nextCursor = myRoom->params[7];
        myRoom->page = 7;
        break;
    case 1:
        r.nextCursor = myRoom->params[9];
        myRoom->page = 9;
        break;
    }
    MyRoom_SetParam(&myRoom->state, &r);
    Layout_PlayMotion(&myRoom->background, 0x13, 1, 0);
    MyRoom_SetPhase((MyRoom *)&myRoom->state, 0x1A);
}

void MyRoom_DrawPage0(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param.cursor;
    struct MyRoomItem *it = myRoom->topItems;
    for (i = 0; i < myRoom->topCount; i++, it++) {
        const char *txt = (const char *)Chunk_Find((int *)(myRoom->file), it->textId);
        const char *name = it->name;
        if (txt && name) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, name);
            if (*p124 == i) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
                const char *txt2 = (const char *)Chunk_Find((int *)(myRoom->file), it->helpTextId);
                if (txt2) {
                    Vec2Zero pos2;
                    LayoutColor col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, "help01"), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, "help01");
                    Layout_DrawText(&myRoom->background, (const Vec2 *)&pos2,
                        (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale), txt2, col2.word, 0x10, 3);
                }
                MyRoom_HighlightPart(myRoom, (const char *)it->part, i == 0);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                txt, col.word, 0x10, 3);
        }
    }
}

void MyRoom_DrawPage2(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param.cursor;
    struct MyRoomItem *it = myRoom->playerCostumes;
    for (i = 0; i < myRoom->playerCostumeCount; i++, it++) {
        const char *txt = (const char *)Chunk_Find((int *)(myRoom->file), it->textId);
        const char *name = it->name;
        if (txt && name) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsPlayerCostume(myRoom, it->costumeId)) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            } else if (*p124 == i) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                txt, col.word, 0x10, 3);
            if (*p124 == i) {
                const char *txt2 = (const char *)Chunk_Find((int *)(myRoom->file), it->helpTextId);
                if (txt2) {
                    Vec2Zero pos2;
                    LayoutColor col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, "help01"), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, "help01");
                    Layout_DrawText(&myRoom->background, (const Vec2 *)&pos2,
                        (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale), txt2, col2.word, 0x10, 3);
                }
                MyRoom_HighlightPart(myRoom, (const char *)it->part, false);
            }
        }
    }
}

void MyRoom_DrawPage3(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param.cursor;
    struct MyRoomItem *it = myRoom->servantCostumes;
    for (i = 0; i < myRoom->servantCostumeCount; i++, it++) {
        const char *txt = (const char *)Chunk_Find((int *)(myRoom->file), it->textId);
        const char *name = it->name;
        if (txt && name) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsServantCostume(myRoom, it->costumeId)) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            } else if (*p124 == i) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                txt, col.word, 0x10, 3);
            if (*p124 == i) {
                const char *txt2 = (const char *)Chunk_Find((int *)(myRoom->file), it->helpTextId);
                if (txt2) {
                    Vec2Zero pos2;
                    LayoutColor col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, "help01"), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, "help01");
                    Layout_DrawText(&myRoom->background, (const Vec2 *)&pos2,
                        (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale), txt2, col2.word, 0x10, 3);
                }
                MyRoom_HighlightPart(myRoom, (const char *)it->part, false);
            }
        }
    }
}

void MyRoom_DrawPage1(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param.cursor;
    for (i = 0; i < 3; i++) {
        const char *txt = (const char *)Chunk_Find((int *)(myRoom->file), i + 0xA);
        if (txt) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(
                &myRoom->background, Layout_FindPart(&myRoom->background, (g_MyRoomFontParts[i])), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, g_MyRoomFontParts[i]);
            if (*p124 == i) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
                const char *txt2 = (const char *)Chunk_Find((int *)(myRoom->file), i + 0x3F2);
                if (txt2) {
                    Vec2Zero pos2;
                    LayoutColor col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, "help01"), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, "help01");
                    Layout_DrawText(&myRoom->background, (const Vec2 *)&pos2,
                        (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale), txt2, col2.word, 0x10, 3);
                }
                MyRoom_HighlightPart(myRoom, (const char *)g_MyRoomRows[i].part, false);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                txt, col.word, 0x10, 3);
        }
    }
}

void MyRoom_DrawPage4(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param.cursor;
    struct MyRoomItem *it = myRoom->items3;
    for (i = 0; i < myRoom->items3Count; i++, it++) {
        const char *txt = (const char *)Chunk_Find((int *)(myRoom->file), it->textId);
        const char *name = it->name;
        if (txt && name) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsServantCostume(myRoom, it->costumeId)) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            } else if (*p124 == i) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
                const char *txt2 = (const char *)Chunk_Find((int *)(myRoom->file), it->helpTextId);
                if (txt2) {
                    Vec2Zero pos2;
                    LayoutColor col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, "help01"), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, "help01");
                    Layout_DrawText(&myRoom->background, (const Vec2 *)&pos2,
                        (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale), txt2, col2.word, 0x10, 3);
                }
                MyRoom_HighlightPart(myRoom, (const char *)it->part, false);
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                txt, col.word, 0x10, 3);
        }
    }
}

void MyRoom_DrawPage5(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param.cursor;
    for (i = 0; i < 3; i++) {
        const char *txt = (const char *)Chunk_Find((int *)(myRoom->file), i + 0x50);
        if (txt) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(
                &myRoom->background, Layout_FindPart(&myRoom->background, (g_MyRoomFontParts[i])), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, g_MyRoomFontParts[i]);
            if (*p124 == i) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
                const char *txt2 = (const char *)Chunk_Find((int *)(myRoom->file), i + 0x438);
                if (txt2) {
                    Vec2Zero pos2;
                    LayoutColor col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, "help01"), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, "help01");
                    Layout_DrawText(&myRoom->background, (const Vec2 *)&pos2,
                        (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale), txt2, col2.word, 0x10, 3);
                }
                MyRoom_HighlightPart(myRoom, (const char *)g_MyRoomRows[i].part, false);
            }
            if (!MyRoom_HasAccessory(myRoom) && i == 2) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                txt, col.word, 0x10, 3);
        }
    }
}

void MyRoom_DrawPage7(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param.cursor;
    struct MyRoomItem *it = myRoom->maleItems;
    for (i = 0; i < myRoom->maleItemCount; i++, it++) {
        const char *txt = (const char *)Chunk_Find((int *)(myRoom->file), it->textId);
        const char *name = it->name;
        if (txt && name) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsPlayerItem(myRoom, it->costumeId)) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            } else if (*p124 == i) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
                MyRoom_HighlightPart(myRoom, (const char *)it->part, false);
            }
            if (!MyRoom_HasOtherCostume(myRoom) && i == myRoom->maleItemCount - 1) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            }
            if (*p124 == i) {
                const char *txt2 = (const char *)Chunk_Find((int *)(myRoom->file), it->helpTextId);
                if (txt2) {
                    Vec2Zero pos2;
                    LayoutColor col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, "help01"), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, "help01");
                    Layout_DrawText(&myRoom->background, (const Vec2 *)&pos2,
                        (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale), txt2, col2.word, 0x10, 3);
                }
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                txt, col.word, 0x10, 3);
        }
    }
}

void MyRoom_DrawPage9(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param.cursor;
    struct MyRoomItem *it = myRoom->femaleItems;
    for (i = 0; i < myRoom->femaleItemCount; i++, it++) {
        const char *txt = (const char *)Chunk_Find((int *)(myRoom->file), it->textId);
        const char *name = it->name;
        if (txt && name) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsPlayerItem(myRoom, it->costumeId)) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            } else if (*p124 == i) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
                MyRoom_HighlightPart(myRoom, (const char *)it->part, false);
            }
            if (!MyRoom_HasOtherCostume(myRoom) && i == myRoom->femaleItemCount - 1) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            }
            if (*p124 == i) {
                const char *txt2 = (const char *)Chunk_Find((int *)(myRoom->file), it->helpTextId);
                if (txt2) {
                    Vec2Zero pos2;
                    LayoutColor col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, "help01"), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, "help01");
                    Layout_DrawText(&myRoom->background, (const Vec2 *)&pos2,
                        (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale), txt2, col2.word, 0x10, 3);
                }
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                txt, col.word, 0x10, 3);
        }
    }
}

void MyRoom_HighlightPart(MyRoom *myRoom, const char *name, unsigned char both)
{
    Layout *layout = &myRoom->background;
    LayoutColor c = Layout_GetPartColorNamed(layout, name);
    c.rgba[0] = 0xD;
    c.rgba[1] = 0x30;
    c.rgba[2] = 0x48;
    Layout_SetPartColorNamed(layout, name, c);
    if (both) {
        LayoutColor d = Layout_GetPartColorNamed(layout, "icon");
        d.rgba[0] = 0xD;
        d.rgba[1] = 0x30;
        d.rgba[2] = 0x48;
        Layout_SetPartColorNamed(layout, "icon", d);
    }
}

int MyRoom_IsPlayerCostume(MyRoom *myRoom, int x)
{
    unsigned int v = -1;
    switch (g_Save.playerOutfit) {
    case 0:
        v = 8;
        break;
    case 1:
        v = 9;
        break;
    case 2:
        v = 0xA;
        break;
    case 3:
        v = 0xB;
        break;
    }
    if (x != v)
        return 0;
    return 1;
}

int MyRoom_IsServantCostume(MyRoom *myRoom, int x)
{
    unsigned int v = -1;
    switch (g_Save.servantCostume) {
    case 0:
        v = 0xE;
        break;
    case 1:
        v = 0xF;
        break;
    case 2:
        v = 0x10;
        break;
    case 3:
        v = 0x11;
        break;
    case 4:
        v = 0x12;
        break;
    }
    if (x != v)
        return 0;
    return 1;
}

int MyRoom_IsPlayerItem(MyRoom *myRoom, int x)
{
    Actor *actor = Actor_FindById(g_Save.playerId);
    if (!actor)
        return 0;
    unsigned int v = -1;
    if (g_Save.playerId == 0) {
        switch (Actor_GetMaleCostumePart1(actor)) {
        case 0:
            v = 0x1A;
            break;
        case 1:
            v = 0x1B;
            break;
        case 2:
            v = 0x1C;
            break;
        case 3:
            v = 0x1D;
            break;
        case 4:
            v = 0x1E;
            break;
        }
    } else if (g_Save.playerId == 1) {
        switch (Actor_GetFemaleCostumePart1(actor)) {
        case 0:
            v = 0x20;
            break;
        case 1:
            v = 0x21;
            break;
        case 2:
            v = 0x22;
            break;
        case 3:
            v = 0x23;
            break;
        case 4:
            v = 0x24;
            break;
        }
    }
    if (x != v)
        return 0;
    return 1;
}

int MyRoom_HasAccessory(MyRoom *myRoom)
{
    int r0 = (int)Actor_FindById(g_Save.playerId);
    if (r0 == 0) {
        return 0;
    }
    int r1 = Actor_HasAccessory((Actor *)r0);
    return r1;
}

int MyRoom_HasOtherCostume(MyRoom *myRoom)
{
    int r0 = (int)Actor_FindById(g_Save.playerId);
    if (r0 == 0) {
        return 0;
    }
    int r1 = Actor_HasOtherCostume((Actor *)r0);
    return r1;
}

void MyRoom_SetViewerActive(MyRoom *myRoom, unsigned char on)
{
    unsigned char prev = myRoom->viewerActive;
    Actor *actor;
    if (on == 1) {
        ScreenFilter_SetEnabled(0);
        actor = Actor_FindById(g_Save.playerId);
        if (actor != 0)
            actor->stateFlags &= ~(ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED);
        actor = Actor_FindById(g_Save.servantId);
        if (actor != 0)
            actor->stateFlags |= ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED;
        myRoom->viewerActive = 1;
        if (prev != myRoom->viewerActive)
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
        if (prev != myRoom->viewerActive)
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
    Layout_SetPartNamed((Layout *)&o->background, g_MyRoomCharaPart, part);
    if (o->mode == 3)
        Layout_ShowPartNamed((Layout *)&o->background, g_MyRoomCharaPart, 1);
    else
        Layout_ShowPartNamed((Layout *)&o->background, g_MyRoomCharaPart, 0);
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)&o->background, Layout_FindPart((Layout *)&o->background, "cursor"), (Vec2 *)&pos);
    if (o->glassPickerActive == 1) {
        pos.x += off.glassColumn * 145.0f;
        pos.y += off.glassRow * 21.0f;
        SetPos(&o->popup, pos);
    } else if (o->legPickerActive == 1) {
        pos.x += off.legColumn * 145.0f;
        pos.y += off.legRow * 21.0f;
        SetPos(&o->popup, pos);
    } else {
        pos.y += off.cursor * 21.0f;
        SetPos(&o->popup, pos);
    }
    LayoutColor color = Layout_GetPartColorNamed((Layout *)&o->background, "cursor");
    SetAllPartColor(&o->popup, color);
    switch (o->mode) {
    case 0:
        MyRoom_DrawPage0((MyRoom *)o);
        break;
    case 2:
        MyRoom_DrawPage2((MyRoom *)o);
        break;
    case 3:
        MyRoom_DrawPage3((MyRoom *)o);
        break;
    case 1:
        MyRoom_DrawPage1((MyRoom *)o);
        break;
    case 4:
        MyRoom_DrawPage4((MyRoom *)o);
        break;
    case 5:
        MyRoom_DrawPage5((MyRoom *)o);
        break;
    case 7:
        MyRoom_DrawPage7((MyRoom *)o);
        break;
    case 9:
        MyRoom_DrawPage9((MyRoom *)o);
        break;
    case 6:
    case 8:
    case 10:
        MyRoom_DrawPage10((MyRoom *)o);
        break;
    }
    Layout_ShowPartNamed((Layout *)&o->background, "icon", o->iconVisible);
    if (o->viewerActive) {
        Layout_NegatePriorities((Layout *)&o->background);
        Layout_Draw((Layout *)&o->background);
        Layout_RestorePriorities((Layout *)&o->background);
    } else {
        Layout_Draw((Layout *)&o->background);
    }
    Layout_Draw((Layout *)&o->main);
    MenuIndicator_Draw((Layout *)&o->popup);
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
    for (unsigned int i = 0; i < (n); i++) {                                                                           \
        ClearItem(&(arr)[i]);                                                                                          \
    }

MyRoom *MyRoom_Ctor(MyRoom *myRoom)
{
    MyRoom *menu = (MyRoom *)myRoom;
    Task_Ctor((Task *)menu, 0);
    menu->vtable = MyRoom_vtable;
    Layout_Init((Layout *)&menu->background);
    Layout_Init((Layout *)&menu->main);
    void *p110 = &menu->state;
    MyRoomState_Ctor((StateOf<MyRoomParam> *)p110);
    Layout_Ctor((Layout *)&menu->popup);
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
    MyRoom_BuildTopItems((MyRoom *)menu);
    MyRoom_BuildPlayerCostumes((MyRoom *)menu);
    MyRoom_BuildServantCostumes((MyRoom *)menu);
    MyRoom_BuildItems3((MyRoom *)menu);
    MyRoom_BuildItemsMale((MyRoom *)menu);
    MyRoom_BuildItemsFemale((MyRoom *)menu);
    Task_AddChild((Task *)g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 2);
    MyRoom_SetState((ScreenState *)p110, MyRoom_LoadAssets2_method, 0);
    return menu;
}

inline void SetC(Layout *self, LayoutColor c)
{
    for (int i = 0; i < self->partCount; i++)
        Layout_OverridePartColor((Layout *)self, i, c);
}

struct Obj {
    char p[0x80];

    Obj() { CharaViewer_Ctor((CharaViewer *)this); }

    static void *operator new(unsigned n) { return Mem_New(n); }
};

extern "C" {
void MyRoom_UpdateOpen(MyRoom *c)
{
    MyRoomParam info = c->param;
    switch (c->state.phase) {
    case 0: {
        Vec2A p;
        c->view = new Obj;
        Layout_Setup((Layout *)&c->background, 0x442, 0x442, 0x299, 0, true);
        Layout_PlayMotion((Layout *)&c->background, 0, 1, 0);
        NamedId t[5] = {{"tonedown", 0x134000C}, {"title02", 0x134000C}, {"list_add", 0x134000C}, {"help00", 0x1340011},
            {"chr_bg", 0x134000C}};
        for (int i = 0; i < sizeof(t) / sizeof(t[0]); i++)
            Layout_SetPartNamed((Layout *)&c->background, t[i].name, t[i].id);
        Layout_SetPartNamed((Layout *)&c->background, "list_nm04", 0x2990001);
        if (g_Save.playerId == 1) {
            Layout_SetPartSlotNamed((Layout *)&c->background, "list_nm00", 0x2990019, 5);
            Layout_SetPartSlotNamed((Layout *)&c->background, "list_nm01", 0x2990019, 3);
            Layout_SetPartSlotNamed((Layout *)&c->background, "list_nm01", 0x2990019, 5);
            Layout_SetPartSlotNamed((Layout *)&c->background, "list_nm02", 0x2990019, 4);
            Layout_SetPartSlotNamed((Layout *)&c->background, "list_nm03", 0x2990019, 2);
            Layout_SetPartSlotNamed((Layout *)&c->background, "list_nm04", 0x2990019, 3);
        }
        Layout_Setup((Layout *)&c->main, 0x445, 0x442, 0x299, 0, true);
        switch (g_Save.servantId) {
        case CHARA_SABER:
            Layout_SetPartNamed((Layout *)&c->main, "chara1", 0x299003C);
            Layout_SetPartNamed((Layout *)&c->main, "chara2", 0x299003D);
            break;
        case CHARA_ARCHER:
            Layout_SetPartNamed((Layout *)&c->main, "chara1", 0x2990038);
            Layout_SetPartNamed((Layout *)&c->main, "chara2", 0x2990039);
            break;
        case CHARA_CASTER:
            Layout_SetPartNamed((Layout *)&c->main, "chara1", 0x299003E);
            Layout_SetPartNamed((Layout *)&c->main, "chara2", 0x299003F);
            break;
        case CHARA_GILGAMESH:
            Layout_SetPartNamed((Layout *)&c->main, "chara1", 0x299003A);
            Layout_SetPartNamed((Layout *)&c->main, "chara2", 0x299003B);
            break;
        }
        Layout_SetLayer((Layout *)&c->main, 1);
        Layout_SetFlags((Layout *)&c->main, g_LayoutHidden);
        MenuIndicator_Init((Layout *)&c->popup);
        LayoutColor k;
        k.word = 0;
        SetC(&c->popup, k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets((Layout *)&c->popup, (const Vec2 *)&p);
        Layout_SetPriority((Layout *)&c->popup, 0xE);
        MyRoom_SetPhase((MyRoom *)&c->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop((Layout *)&c->background)) {
            c->ready = 1;
            MyRoom_SetState((ScreenState *)&c->state, MyRoom_UpdateSelect_method, 0);
        }
        break;
    }
}
}

#define PLAY(m, r) Layout_PlayMotion(&c->background, m, 1, r)
#define STATE(n) MyRoom_SetPhase((MyRoom *)&c->state, n)
#define MOVE()                                                                                                         \
    int n = MyRoom_GetItemCount((MyRoom *)c);                                                                          \
    MyRoomParam t = c->param;                                                                                          \
    MenuInput_SelectUpDownWrap((Selection *)&t.cursor, n, 0);                                                          \
    MyRoom_SetParam(&c->state, (const MyRoomParam *)&t)
#define ENTER()                                                                                                        \
    c->mode = c->page;                                                                                                 \
    MyRoomParam t = c->param;                                                                                          \
    t.cursor = t.nextCursor;                                                                                           \
    MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);                                                               \
    c->result = c->pendingResult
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
    if (MyRoom_HasOtherCostume((MyRoom *)c)) {                                                                         \
        c->page = k;                                                                                                   \
        PLAY(0x12, 0);                                                                                                 \
        STATE(0x18);                                                                                                   \
        c->pendingResult = 0x1F;                                                                                       \
        c->params[9] = t.cursor;                                                                                       \
        Se_Play(SE_CONFIRM);                                                                                           \
    } else {                                                                                                           \
        Se_Play(SE_REFUSED);                                                                                           \
    }
extern "C" {
void MyRoom_UpdateSelect(MyRoom *c)
{
    c->result = -1;
    switch (c->state.phase) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            switch (c->mode) {
            case 0:
                MyRoom_StartClose((int)c);
                break;
            case 1:
                MyRoom_BackToTop((MyRoom *)c);
                break;
            case 2:
                MyRoom_OpenPage1((MyRoom *)c);
                break;
            case 3:
                MyRoom_OpenPage1Alt((MyRoom *)c);
                break;
            }
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoom_GetItemCount((MyRoom *)c);
            MyRoomParam t = c->param;
            switch (c->mode) {
            case 0: {
                int cmd = c->topItems[t.cursor].costumeId;
                if (cmd == 0) {
                    PLAY(5, 0);
                    STATE(3);
                } else if (cmd == 1) {
                    c->params[0] = t.cursor;
                    c->page = 1;
                    PLAY(1, 0);
                    STATE(1);
                    t.nextCursor = c->params[1];
                    MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);
                } else if (cmd == 2) {
                    PLAY(5, 0);
                    STATE(3);
                } else if (cmd == 4) {
                    MyRoom_StartClose((int)c);
                } else if (cmd == 3) {
                    PLAY(5, 0);
                    STATE(5);
                }
                c->pendingResult = cmd;
                Se_Play(SE_CONFIRM);
                break;
            }
            case 1:
                if (t.cursor == 0) {
                    c->params[1] = t.cursor;
                    c->page = 2;
                    c->pendingResult = 5;
                    PLAY(2, 0);
                    STATE(1);
                    t.nextCursor = c->params[2];
                    MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);
                } else if (t.cursor == 1) {
                    c->params[1] = t.cursor;
                    c->page = 3;
                    c->pendingResult = 6;
                    PLAY(2, 0);
                    Layout_SetPartSlotNamed(&c->background, "list_nm04", 0x2990000, 2);
                    STATE(1);
                    t.nextCursor = c->params[3];
                    MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);
                } else if (t.cursor == 2) {
                    MyRoom_BackToTop((MyRoom *)c);
                }
                Se_Play(SE_CONFIRM);
                break;
            case 2: {
                int cmd = c->playerCostumes[t.cursor].costumeId;
                if (MyRoom_IsPlayerCostume((MyRoom *)c, cmd)) {
                    Se_Play(SE_REFUSED);
                    return;
                }
                switch (cmd) {
                case 0xC: {
                    MyRoomParam u = c->param;
                    c->params[2] = u.cursor;
                    u.nextCursor = c->params[4];
                    MyRoom_SetParam(&c->state, (const MyRoomParam *)&u);
                    c->page = 4;
                    PLAY(0xA, 0);
                    STATE(0xC);
                    break;
                }
                case 0xD:
                    MyRoom_OpenPage1((MyRoom *)c);
                    break;
                default:
                    STATE(0xA);
                    break;
                }
                c->pendingResult = cmd;
                Se_Play(SE_CONFIRM);
                break;
            }
            case 3: {
                int cmd = c->servantCostumes[t.cursor].costumeId;
                if (MyRoom_IsServantCostume((MyRoom *)c, cmd)) {
                    Se_Play(SE_REFUSED);
                    return;
                }
                if (cmd == 0x13) {
                    MyRoom_OpenPage1Alt((MyRoom *)c);
                } else {
                    c->changed = 1;
                    PLAY(6, 0);
                    STATE(7);
                }
                c->pendingResult = cmd;
                Se_Play(SE_CONFIRM);
                break;
            }
            }
        } else {
            MOVE();
        }
        break;
    case 1:
        if ((c->background.motion == 1 || c->background.motion == 2 || c->background.motion == 3 ||
                c->background.motion == 4) &&
            Layout_GetFrame(&c->background) == 5) {
            MyRoomParam t = c->param;
            t.cursor = t.nextCursor;
            MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);
            c->mode = c->page;
            if (c->mode == 0)
                Layout_SetPartNamed(&c->background, "list_nm04", 0x2990001);
            c->result = c->pendingResult;
        }
        if (Layout_IsMotionStop(&c->background))
            STATE(0);
        break;
    case 2:
        if (Layout_IsMotionStop(&c->background))
            MyRoom_SetState((ScreenState *)&c->state, MyRoom_StartOpen_method, 0);
        break;
    case 3:
        if (Layout_IsMotionStop(&c->background)) {
            c->changed = 1;
            STATE(4);
            c->result = c->pendingResult;
        }
        break;
    case 4:
        if (!c->changed) {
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
        if (Layout_IsMotionStop(&c->background)) {
            c->result = c->pendingResult;
            STATE(8);
        }
        break;
    case 8:
        if (!c->changed) {
            PLAY(6, 1);
            STATE(9);
        }
        break;
    case 9:
        if (Layout_IsMotionStop(&c->background)) {
            c->pendingResult = -1;
            STATE(0);
        }
        break;
    case 10: {
        const MyRoomParam &t = c->param;
        switch (c->playerCostumes[t.cursor].costumeId) {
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
        if (Pak_IsIdle()) {
            const MyRoomParam &t = c->param;
            switch (c->playerCostumes[t.cursor].costumeId) {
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
        break;
    case 12:
        if (Layout_GetFrame(&c->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->background)) {
            MyRoom_SetViewerActive((MyRoom *)c, 1);
            STATE(0xD);
        }
        break;
    case 13:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_SetViewerActive((MyRoom *)c, 0);
            MyRoom_OpenPage2((MyRoom *)c);
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoom_GetItemCount((MyRoom *)c);
            MyRoomParam t = c->param;
            int cmd = c->items3[t.cursor].costumeId;
            if (cmd == 0x14) {
                c->page = 5;
                PLAY(0xC, 0);
                STATE(0xF);
                c->params[4] = t.cursor;
                t.nextCursor = c->params[5];
            } else if (cmd == 0x15) {
                c->page = 7;
                PLAY(0x10, 0);
                STATE(0x15);
                c->params[4] = t.cursor;
                t.nextCursor = c->params[7];
            } else if (cmd == 0x16) {
                c->page = 9;
                PLAY(0x10, 0);
                STATE(0x15);
                c->params[4] = t.cursor;
                t.nextCursor = c->params[9];
            }
            MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);
            c->pendingResult = cmd;
            Se_Play(SE_CONFIRM);
        } else {
            MOVE();
        }
        break;
    case 14:
        if (Layout_GetFrame(&c->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->background))
            STATE(0);
        break;
    case 15:
        if (Layout_GetFrame(&c->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->background))
            STATE(0x10);
        break;
    case 16:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_OpenPage4((MyRoom *)c);
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoom_GetItemCount((MyRoom *)c);
            MyRoomParam t = c->param;
            switch (t.cursor) {
            case 0: {
                c->page = 5;
                g_Save.accessoryFlags |= 1;
                Actor *act = Actor_FindById(g_Save.playerId);
                if (act)
                    Actor_SetAccessoryFlags(act, g_Save.accessoryFlags, g_Save.accessoryFlags2);
                c->pendingResult = 0x17;
                c->params[5] = t.cursor;
                Se_Play(0x18);
                break;
            }
            case 1: {
                c->page = 5;
                g_Save.accessoryFlags &= ~1;
                Actor *act = Actor_FindById(g_Save.playerId);
                if (act)
                    Actor_SetAccessoryFlags(act, g_Save.accessoryFlags, g_Save.accessoryFlags2);
                c->pendingResult = 0x18;
                c->params[5] = t.cursor;
                Se_Play(0x18);
                break;
            }
            case 2:
                if (MyRoom_HasAccessory((MyRoom *)c)) {
                    c->page = 6;
                    PLAY(0xE, 0);
                    STATE(0x12);
                    c->pendingResult = 0x19;
                    c->params[5] = t.cursor;
                    Se_Play(SE_CONFIRM);
                } else {
                    Se_Play(SE_REFUSED);
                }
                break;
            }
            MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);
        } else {
            MOVE();
        }
        break;
    case 17:
        if (Layout_GetFrame(&c->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->background))
            STATE(0xD);
        break;
    case 18:
        if (Layout_GetFrame(&c->background) == 5) {
            c->mode = c->page;
            MyRoomParam t = c->param;
            MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);
            c->result = c->pendingResult;
            c->glassPickerActive = 1;
        }
        if (Layout_IsMotionStop(&c->background))
            STATE(0x13);
        break;
    case 19:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_OpenPage5((MyRoom *)c);
        } else if (MenuInput_IsCirclePressed(-1)) {
            const MyRoomParam &t = c->param;
            int no = t.glassColumn * 6 + t.glassRow + 1;
            int ok = 0;
            Actor *act = Actor_FindById(g_Save.playerId);
            if (act && no != Actor_GetGlassColorId(act) && Actor_ApplyGlassColor(no, act)) {
                g_Save.glassColor = no;
                ok = 1;
            }
            if (ok)
                Se_Play(SE_CONFIRM);
        } else {
            int row = 1, col = 5;
            MyRoomParam t = c->param;
            MenuInput_SelectLeftRightRepeat(&t.glassColumn, row, 0, 1);
            MenuInput_SelectUpDownWrap((Selection *)&t.glassRow, col, 0);
            MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);
        }
        break;
    case 20:
        if (Layout_GetFrame(&c->background) == 5) {
            ENTER();
            c->glassPickerActive = 0;
        }
        if (Layout_IsMotionStop(&c->background))
            STATE(0x10);
        break;
    case 21:
        if (Layout_GetFrame(&c->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->background))
            STATE(0x16);
        break;
    case 22:
        if (MenuInput_IsCrossPressed(1)) {
            switch (g_Save.playerId) {
            case 0:
                MyRoom_ReturnToPage4((MyRoom *)c);
                break;
            case 1:
                MyRoom_ReturnToPage4Alt((MyRoom *)c);
                break;
            }
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoomParam t = c->param;
            switch (g_Save.playerId) {
            case 0:
                if (MyRoom_IsPlayerItem((MyRoom *)c, c->maleItems[t.cursor].costumeId)) {
                    Se_Play(SE_REFUSED);
                    return;
                }
                break;
            case 1:
                if (MyRoom_IsPlayerItem((MyRoom *)c, c->femaleItems[t.cursor].costumeId)) {
                    Se_Play(SE_REFUSED);
                    return;
                }
                break;
            }
            MyRoom_GetItemCount((MyRoom *)c);
            Actor *act = Actor_FindById(g_Save.playerId);
            switch (g_Save.playerId) {
            case 0:
                switch (c->maleItems[t.cursor].costumeId) {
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
                switch (c->femaleItems[t.cursor].costumeId) {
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
        if (Layout_GetFrame(&c->background) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->background))
            STATE(0xD);
        break;
    case 24:
        if (Layout_GetFrame(&c->background) == 5) {
            c->mode = c->page;
            MyRoomParam t = c->param;
            MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);
            c->result = c->pendingResult;
            c->legPickerActive = 1;
        }
        if (Layout_IsMotionStop(&c->background))
            STATE(0x19);
        break;
    case 25:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_OpenCostumePage((MyRoom *)c);
        } else if (MenuInput_IsCirclePressed(-1)) {
            const MyRoomParam &t = c->param;
            int no = t.legColumn * 6 + t.legRow + 1;
            int ok = 0;
            Actor *act = Actor_FindById(g_Save.playerId);
            if (act && no != Actor_GetLegColorId(act) && Actor_ApplyLegColor(no, act)) {
                g_Save.legColor = no;
                ok = 1;
            }
            if (ok)
                Se_Play(SE_CONFIRM);
        } else {
            int row = 1, col = 5;
            MyRoomParam t = c->param;
            MenuInput_SelectLeftRightRepeat(&t.legColumn, row, 0, 1);
            MenuInput_SelectUpDownWrap((Selection *)&t.legRow, col, 0);
            MyRoom_SetParam(&c->state, (const MyRoomParam *)&t);
        }
        break;
    case 26:
        if (Layout_GetFrame(&c->background) == 5) {
            ENTER();
            c->legPickerActive = 0;
        }
        if (Layout_IsMotionStop(&c->background))
            STATE(0x16);
        break;
    }
}
}

static inline int GetCase2(void)
{
    int r = 0;
    switch (g_Save.playerId) {
    case 0:
        r = MyRoom_CountCostumes(0);
        if (MyRoom_CountOwnedCostumes(0) | MyRoom_CountExtraItems(0)) {
            r++;
        }
        break;
    case 1:
        r = MyRoom_CountCostumes(1);
        if (MyRoom_CountOwnedCostumes(1) | MyRoom_CountExtraItems(1)) {
            r++;
        }
        break;
    default:
        break;
    }
    return r;
}

static inline int GetCase3(void)
{
    int r = 0;
    switch (g_Save.servantId) {
    case CHARA_SABER:
        r = MyRoom_CountCostumes(0x11);
        break;
    case CHARA_ARCHER:
        r = MyRoom_CountCostumes(0x12);
        break;
    case CHARA_CASTER:
        r = MyRoom_CountCostumes(0x13);
        break;
    case CHARA_GILGAMESH:
        r = MyRoom_CountCostumes(0x14);
        break;
    default:
        break;
    }
    return r;
}

int MyRoom_GetItemCount(MyRoom *myRoom)
{
    int r = 0;
    switch (myRoom->mode) {
    case 0:
        r = 1;
        if (MyRoom_HasFlag4A(myRoom)) {
            r++;
        }
        if (MyRoom_HasFlag4B(myRoom)) {
            r++;
        }
        if (MyRoom_HasFlag7D(myRoom)) {
            r++;
        }
        break;
    case 1:
        r = 2;
        break;
    case 2:
        r = GetCase2();
        break;
    case 3:
        r = GetCase3();
        break;
    case 4:
        r = 0;
        switch (g_Save.playerId) {
        case 0:
            if (MyRoom_CountOwnedCostumes(0)) {
                r++;
            }
            if (MyRoom_CountExtraItems(0)) {
                r++;
            }
            break;
        case 1:
            if (MyRoom_CountOwnedCostumes(1)) {
                r++;
            }
            if (MyRoom_CountExtraItems(1)) {
                r++;
            }
            break;
        }
        r--;
        break;
    case 5:
        r = 2;
        break;
    case 6:
        r = 11;
        break;
    case 7:
        r = myRoom->maleItemCount - 1;
        break;
    case 8:
        r = 11;
        break;
    case 9:
        r = myRoom->femaleItemCount - 1;
        break;
    case 10:
        r = 11;
        break;
    }
    if (r < 0) {
        r = 0;
    }
    return r;
}

void MyRoom_BuildTopItems(MyRoom *myRoom)
{
    float y;
    int n;
    unsigned char flag;
    if (myRoom->topCount > 0)
        return;
    y = 0.0f;
    n = 0;
    myRoom->topItems[n].textId = 0;
    myRoom->topItems[n].helpTextId = 0x3E8;
    myRoom->topItems[n].name = g_MyRoomFontParts[0];
    myRoom->topItems[n].part = g_MyRoomRows[0].part;
    myRoom->topItems[n].part2 = g_MyRoomRows[0].part2;
    myRoom->topItems[n].part3 = g_MyRoomRows[0].part3;
    myRoom->topItems[n].offsetY = y;
    myRoom->topItems[n].costumeId = 0;
    n++;
    if (MyRoom_HasFlag4A(myRoom)) {
        myRoom->topItems[n].textId = 1;
        myRoom->topItems[n].helpTextId = 0x3E9;
        myRoom->topItems[n].name = g_MyRoomFontParts[1];
        myRoom->topItems[n].part = g_MyRoomRows[1].part;
        myRoom->topItems[n].part2 = g_MyRoomRows[1].part2;
        myRoom->topItems[n].part3 = g_MyRoomRows[1].part3;
        myRoom->topItems[n].offsetY = y;
        myRoom->topItems[n].costumeId = 1;
        n++;
    } else {
        y -= 21.0f;
    }
    if (MyRoom_HasFlag4B(myRoom)) {
        myRoom->topItems[n].textId = 2;
        myRoom->topItems[n].helpTextId = 0x3EA;
        myRoom->topItems[n].name = g_MyRoomFontParts[2];
        myRoom->topItems[n].part = g_MyRoomRows[2].part;
        myRoom->topItems[n].part2 = g_MyRoomRows[2].part2;
        myRoom->topItems[n].part3 = g_MyRoomRows[2].part3;
        myRoom->topItems[n].offsetY = y;
        myRoom->topItems[n].costumeId = 2;
        n++;
    } else {
        y -= 21.0f;
    }
    if (MyRoom_HasFlag7D(myRoom)) {
        myRoom->topItems[n].textId = 3;
        myRoom->topItems[n].helpTextId = 0x3EB;
        myRoom->topItems[n].name = g_MyRoomFontParts[3];
        myRoom->topItems[n].part = g_MyRoomRows[3].part;
        myRoom->topItems[n].part2 = g_MyRoomRows[3].part2;
        myRoom->topItems[n].part3 = g_MyRoomRows[3].part3;
        myRoom->topItems[n].offsetY = y;
        myRoom->topItems[n].costumeId = 3;
        n++;
    } else {
        y -= 21.0f;
    }
    flag = 0;
    if (Flag_Get(0x2A) || Flag_Get(0x3A9)) {
        flag = 1;
    }
    int f2 = flag & 0xFF;
    myRoom->topItems[n].textId = f2 ? 5 : 4;
    myRoom->topItems[n].helpTextId = f2 ? 0x3ED : 0x3EC;
    myRoom->topItems[n].name = g_MyRoomFontParts[4];
    myRoom->topItems[n].part = g_MyRoomRows[4].part;
    myRoom->topItems[n].part2 = g_MyRoomRows[4].part2;
    myRoom->topItems[n].part3 = g_MyRoomRows[4].part3;
    myRoom->topItems[n].offsetY = y;
    myRoom->topItems[n].costumeId = 4;
    n++;
    myRoom->topCount = n;
}

void MyRoom_BuildPlayerCostumes(MyRoom *myRoom)
{
    int kind, id1, id2;
    float y;
    int n;
    if (myRoom->playerCostumeCount > 0)
        return;
    kind = -1;
    id1 = -1;
    id2 = -1;
    switch (g_Save.playerId) {
    case 0:
        kind = 0x19;
        id1 = 0x14;
        id2 = 0x3FC;
        break;
    case 1:
        kind = 0x1A;
        id1 = 0x1A;
        id2 = 0x402;
        break;
    }
    y = 0.0f;
    n = 0;
    if (Item_IsOwned(kind, 0)) {
        myRoom->playerCostumes[n].textId = id1;
        myRoom->playerCostumes[n].helpTextId = id2;
        myRoom->playerCostumes[n].name = g_MyRoomFontParts[0];
        myRoom->playerCostumes[n].part = g_MyRoomRows[0].part;
        myRoom->playerCostumes[n].part2 = g_MyRoomRows[0].part2;
        myRoom->playerCostumes[n].part3 = g_MyRoomRows[0].part3;
        myRoom->playerCostumes[n].offsetY = y;
        myRoom->playerCostumes[n].costumeId = 8;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 1)) {
        myRoom->playerCostumes[n].textId = id1;
        myRoom->playerCostumes[n].helpTextId = id2;
        myRoom->playerCostumes[n].name = g_MyRoomFontParts[1];
        myRoom->playerCostumes[n].part = g_MyRoomRows[1].part;
        myRoom->playerCostumes[n].part2 = g_MyRoomRows[1].part2;
        myRoom->playerCostumes[n].part3 = g_MyRoomRows[1].part3;
        myRoom->playerCostumes[n].offsetY = y;
        myRoom->playerCostumes[n].costumeId = 9;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 2)) {
        myRoom->playerCostumes[n].textId = id1;
        myRoom->playerCostumes[n].helpTextId = id2;
        myRoom->playerCostumes[n].name = g_MyRoomFontParts[2];
        myRoom->playerCostumes[n].part = g_MyRoomRows[2].part;
        myRoom->playerCostumes[n].part2 = g_MyRoomRows[2].part2;
        myRoom->playerCostumes[n].part3 = g_MyRoomRows[2].part3;
        myRoom->playerCostumes[n].offsetY = y;
        myRoom->playerCostumes[n].costumeId = 0xA;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 3)) {
        myRoom->playerCostumes[n].textId = id1;
        myRoom->playerCostumes[n].helpTextId = id2;
        myRoom->playerCostumes[n].name = g_MyRoomFontParts[3];
        myRoom->playerCostumes[n].part = g_MyRoomRows[3].part;
        myRoom->playerCostumes[n].part2 = g_MyRoomRows[3].part2;
        myRoom->playerCostumes[n].part3 = g_MyRoomRows[3].part3;
        myRoom->playerCostumes[n].offsetY = y;
        myRoom->playerCostumes[n].costumeId = 0xB;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    switch (g_Save.playerId) {
    case 0:
        if (MyRoom_CountOwnedCostumes(g_Save.playerId) > 0) {
            myRoom->playerCostumes[n].textId = id1;
            myRoom->playerCostumes[n].helpTextId = id2;
            myRoom->playerCostumes[n].name = g_MyRoomFontParts[4];
            myRoom->playerCostumes[n].part = g_MyRoomRows[4].part;
            myRoom->playerCostumes[n].part2 = g_MyRoomRows[4].part2;
            myRoom->playerCostumes[n].part3 = g_MyRoomRows[4].part3;
            myRoom->playerCostumes[n].offsetY = y;
            myRoom->playerCostumes[n].costumeId = 0xC;
            n++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        break;
    case 1:
        if (MyRoom_CountOwnedCostumes(g_Save.playerId) > 0) {
            myRoom->playerCostumes[n].textId = id1;
            myRoom->playerCostumes[n].helpTextId = id2;
            myRoom->playerCostumes[n].name = g_MyRoomFontParts[4];
            myRoom->playerCostumes[n].part = g_MyRoomRows[4].part;
            myRoom->playerCostumes[n].part2 = g_MyRoomRows[4].part2;
            myRoom->playerCostumes[n].part3 = g_MyRoomRows[4].part3;
            myRoom->playerCostumes[n].offsetY = y;
            myRoom->playerCostumes[n].costumeId = 0xC;
            n++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        break;
    }
    myRoom->playerCostumes[n].textId = id1;
    myRoom->playerCostumes[n].helpTextId = id2;
    myRoom->playerCostumes[n].name = g_MyRoomFontParts[5];
    myRoom->playerCostumes[n].part = g_MyRoomRows[5].part;
    myRoom->playerCostumes[n].part2 = g_MyRoomRows[5].part2;
    myRoom->playerCostumes[n].part3 = g_MyRoomRows[5].part3;
    myRoom->playerCostumes[n].offsetY = y;
    myRoom->playerCostumes[n].costumeId = 0xD;
    n++;
    myRoom->playerCostumeCount = n;
}

void MyRoom_BuildServantCostumes(MyRoom *myRoom)
{
    int kind, id1, id2;
    float y;
    int n;
    if (myRoom->servantCostumeCount > 0)
        return;
    kind = -1;
    id1 = -1;
    id2 = -1;
    switch (g_Save.servantId) {
    case CHARA_SABER:
        kind = 0x15;
        id1 = 0x28;
        id2 = 0x410;
        break;
    case CHARA_ARCHER:
        kind = 0x16;
        id1 = 0x2E;
        id2 = 0x416;
        break;
    case CHARA_CASTER:
        kind = 0x17;
        id1 = 0x34;
        id2 = 0x41C;
        break;
    case CHARA_GILGAMESH:
        kind = 0x18;
        id1 = 0x3A;
        id2 = 0x422;
        break;
    }
    y = 0.0f;
    n = 0;
    if (Item_IsOwned(kind, 0)) {
        myRoom->servantCostumes[n].textId = id1;
        myRoom->servantCostumes[n].helpTextId = id2;
        myRoom->servantCostumes[n].name = g_MyRoomFontParts[0];
        myRoom->servantCostumes[n].part = g_MyRoomRows[0].part;
        myRoom->servantCostumes[n].part2 = g_MyRoomRows[0].part2;
        myRoom->servantCostumes[n].part3 = g_MyRoomRows[0].part3;
        myRoom->servantCostumes[n].offsetY = y;
        myRoom->servantCostumes[n].costumeId = 0xE;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 1) && g_Save.servantId != CHARA_GILGAMESH) {
        myRoom->servantCostumes[n].textId = id1;
        myRoom->servantCostumes[n].helpTextId = id2;
        myRoom->servantCostumes[n].name = g_MyRoomFontParts[1];
        myRoom->servantCostumes[n].part = g_MyRoomRows[1].part;
        myRoom->servantCostumes[n].part2 = g_MyRoomRows[1].part2;
        myRoom->servantCostumes[n].part3 = g_MyRoomRows[1].part3;
        myRoom->servantCostumes[n].offsetY = y;
        myRoom->servantCostumes[n].costumeId = 0xF;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 2)) {
        myRoom->servantCostumes[n].textId = id1;
        myRoom->servantCostumes[n].helpTextId = id2;
        myRoom->servantCostumes[n].name = g_MyRoomFontParts[2];
        myRoom->servantCostumes[n].part = g_MyRoomRows[2].part;
        myRoom->servantCostumes[n].part2 = g_MyRoomRows[2].part2;
        myRoom->servantCostumes[n].part3 = g_MyRoomRows[2].part3;
        myRoom->servantCostumes[n].offsetY = y;
        myRoom->servantCostumes[n].costumeId = 0x10;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 3)) {
        myRoom->servantCostumes[n].textId = id1;
        myRoom->servantCostumes[n].helpTextId = id2;
        myRoom->servantCostumes[n].name = g_MyRoomFontParts[3];
        myRoom->servantCostumes[n].part = g_MyRoomRows[3].part;
        myRoom->servantCostumes[n].part2 = g_MyRoomRows[3].part2;
        myRoom->servantCostumes[n].part3 = g_MyRoomRows[3].part3;
        myRoom->servantCostumes[n].offsetY = y;
        myRoom->servantCostumes[n].costumeId = 0x11;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 4)) {
        myRoom->servantCostumes[n].textId = id1;
        myRoom->servantCostumes[n].helpTextId = id2;
        myRoom->servantCostumes[n].name = g_MyRoomFontParts[4];
        myRoom->servantCostumes[n].part = g_MyRoomRows[4].part;
        myRoom->servantCostumes[n].part2 = g_MyRoomRows[4].part2;
        myRoom->servantCostumes[n].part3 = g_MyRoomRows[4].part3;
        myRoom->servantCostumes[n].offsetY = y;
        myRoom->servantCostumes[n].costumeId = 0x12;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    myRoom->servantCostumes[n].textId = id1;
    myRoom->servantCostumes[n].helpTextId = id2;
    myRoom->servantCostumes[n].name = g_MyRoomFontParts[5];
    myRoom->servantCostumes[n].part = g_MyRoomRows[5].part;
    myRoom->servantCostumes[n].part2 = g_MyRoomRows[5].part2;
    myRoom->servantCostumes[n].part3 = g_MyRoomRows[5].part3;
    myRoom->servantCostumes[n].offsetY = y;
    myRoom->servantCostumes[n].costumeId = 0x13;
    n++;
    myRoom->servantCostumeCount = n;
}

void MyRoom_BuildItems3(MyRoom *myRoom)
{
    float y;
    int n;
    if (myRoom->items3Count > 0)
        return;
    y = 0.0f;
    n = 0;
    switch (g_Save.playerId) {
    case 0:
        if (MyRoom_CountExtraItems(0)) {
            myRoom->items3[0].textId = 0x46;
            myRoom->items3[0].helpTextId = 0x42E;
            myRoom->items3[0].name = g_MyRoomFontParts[0];
            myRoom->items3[0].part = g_MyRoomRows[0].part;
            myRoom->items3[0].part2 = g_MyRoomRows[0].part2;
            myRoom->items3[0].part3 = g_MyRoomRows[0].part3;
            myRoom->items3[0].offsetY = y;
            myRoom->items3[0].costumeId = 0x14;
            n = 1;
        } else {
            y -= 21.0f;
        }
        if (MyRoom_CountOwnedCostumes(0)) {
            myRoom->items3[n].textId = 0x47;
            myRoom->items3[n].helpTextId = 0x42F;
            myRoom->items3[n].name = g_MyRoomFontParts[1];
            myRoom->items3[n].part = g_MyRoomRows[1].part;
            myRoom->items3[n].part2 = g_MyRoomRows[1].part2;
            myRoom->items3[n].part3 = g_MyRoomRows[1].part3;
            myRoom->items3[n].offsetY = y;
            myRoom->items3[n].costumeId = 0x15;
            n++;
        }
        break;
    case 1:
        if (MyRoom_CountExtraItems(1)) {
            myRoom->items3[0].textId = 0x46;
            myRoom->items3[0].helpTextId = 0x42E;
            myRoom->items3[0].name = g_MyRoomFontParts[0];
            myRoom->items3[0].part = g_MyRoomRows[0].part;
            myRoom->items3[0].part2 = g_MyRoomRows[0].part2;
            myRoom->items3[0].part3 = g_MyRoomRows[0].part3;
            myRoom->items3[0].offsetY = y;
            myRoom->items3[0].costumeId = 0x14;
            n = 1;
        } else {
            y -= 21.0f;
        }
        if (MyRoom_CountOwnedCostumes(1)) {
            myRoom->items3[n].textId = 0x48;
            myRoom->items3[n].helpTextId = 0x430;
            myRoom->items3[n].name = g_MyRoomFontParts[1];
            myRoom->items3[n].part = g_MyRoomRows[1].part;
            myRoom->items3[n].part2 = g_MyRoomRows[1].part2;
            myRoom->items3[n].part3 = g_MyRoomRows[1].part3;
            myRoom->items3[n].offsetY = y;
            myRoom->items3[n].costumeId = 0x16;
            n++;
        }
        break;
    }
    myRoom->items3Count = n;
}

void MyRoom_BuildItemsMale(MyRoom *myRoom)
{
    int idx;
    float y;
    int id1, id2;
    if (myRoom->maleItemCount > 0)
        return;
    y = 0.0f;
    idx = 0;
    id1 = 0x5A;
    id2 = 0x442;
    if (g_Save.playerId == 0) {
        if (Item_IsOwned(0x1D, 0)) {
            myRoom->maleItems[idx].textId = id1;
            myRoom->maleItems[idx].helpTextId = id2;
            myRoom->maleItems[idx].name = g_MyRoomFontParts[0];
            myRoom->maleItems[idx].part = g_MyRoomRows[0].part;
            myRoom->maleItems[idx].part2 = g_MyRoomRows[0].part2;
            myRoom->maleItems[idx].part3 = g_MyRoomRows[0].part3;
            myRoom->maleItems[idx].offsetY = y;
            myRoom->maleItems[idx].costumeId = 0x1A;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 1)) {
            myRoom->maleItems[idx].textId = id1;
            myRoom->maleItems[idx].helpTextId = id2;
            myRoom->maleItems[idx].name = g_MyRoomFontParts[1];
            myRoom->maleItems[idx].part = g_MyRoomRows[1].part;
            myRoom->maleItems[idx].part2 = g_MyRoomRows[1].part2;
            myRoom->maleItems[idx].part3 = g_MyRoomRows[1].part3;
            myRoom->maleItems[idx].offsetY = y;
            myRoom->maleItems[idx].costumeId = 0x1B;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 2)) {
            myRoom->maleItems[idx].textId = id1;
            myRoom->maleItems[idx].helpTextId = id2;
            myRoom->maleItems[idx].name = g_MyRoomFontParts[2];
            myRoom->maleItems[idx].part = g_MyRoomRows[2].part;
            myRoom->maleItems[idx].part2 = g_MyRoomRows[2].part2;
            myRoom->maleItems[idx].part3 = g_MyRoomRows[2].part3;
            myRoom->maleItems[idx].offsetY = y;
            myRoom->maleItems[idx].costumeId = 0x1C;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 3)) {
            myRoom->maleItems[idx].textId = id1;
            myRoom->maleItems[idx].helpTextId = id2;
            myRoom->maleItems[idx].name = g_MyRoomFontParts[3];
            myRoom->maleItems[idx].part = g_MyRoomRows[3].part;
            myRoom->maleItems[idx].part2 = g_MyRoomRows[3].part2;
            myRoom->maleItems[idx].part3 = g_MyRoomRows[3].part3;
            myRoom->maleItems[idx].offsetY = y;
            myRoom->maleItems[idx].costumeId = 0x1D;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 4)) {
            myRoom->maleItems[idx].textId = id1;
            myRoom->maleItems[idx].helpTextId = id2;
            myRoom->maleItems[idx].name = g_MyRoomFontParts[4];
            myRoom->maleItems[idx].part = g_MyRoomRows[4].part;
            myRoom->maleItems[idx].part2 = g_MyRoomRows[4].part2;
            myRoom->maleItems[idx].part3 = g_MyRoomRows[4].part3;
            myRoom->maleItems[idx].offsetY = y;
            myRoom->maleItems[idx].costumeId = 0x1E;
            idx++;
        } else {
            y -= 21.0f;
        }
    }
    myRoom->maleItems[idx].textId = 0x5F;
    myRoom->maleItems[idx].helpTextId = 0x447;
    myRoom->maleItems[idx].name = g_MyRoomFontParts[5];
    myRoom->maleItems[idx].part = g_MyRoomRows[5].part;
    myRoom->maleItems[idx].part2 = g_MyRoomRows[5].part2;
    myRoom->maleItems[idx].part3 = g_MyRoomRows[5].part3;
    myRoom->maleItems[idx].offsetY = y;
    myRoom->maleItems[idx].costumeId = 0x1F;
    myRoom->maleItemCount = idx + 1;
}

void MyRoom_BuildItemsFemale(MyRoom *myRoom)
{
    int idx;
    float y;
    int id1, id2;
    if (myRoom->femaleItemCount > 0)
        return;
    y = 0.0f;
    idx = 0;
    id1 = 0x64;
    id2 = 0x44C;
    if (g_Save.playerId == 1) {
        if (Item_IsOwned(0x1E, 0)) {
            myRoom->femaleItems[idx].textId = id1;
            myRoom->femaleItems[idx].helpTextId = id2;
            myRoom->femaleItems[idx].name = g_MyRoomFontParts[0];
            myRoom->femaleItems[idx].part = g_MyRoomRows[0].part;
            myRoom->femaleItems[idx].part2 = g_MyRoomRows[0].part2;
            myRoom->femaleItems[idx].part3 = g_MyRoomRows[0].part3;
            myRoom->femaleItems[idx].offsetY = y;
            myRoom->femaleItems[idx].costumeId = 0x20;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 1)) {
            myRoom->femaleItems[idx].textId = id1;
            myRoom->femaleItems[idx].helpTextId = id2;
            myRoom->femaleItems[idx].name = g_MyRoomFontParts[1];
            myRoom->femaleItems[idx].part = g_MyRoomRows[1].part;
            myRoom->femaleItems[idx].part2 = g_MyRoomRows[1].part2;
            myRoom->femaleItems[idx].part3 = g_MyRoomRows[1].part3;
            myRoom->femaleItems[idx].offsetY = y;
            myRoom->femaleItems[idx].costumeId = 0x21;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 2)) {
            myRoom->femaleItems[idx].textId = id1;
            myRoom->femaleItems[idx].helpTextId = id2;
            myRoom->femaleItems[idx].name = g_MyRoomFontParts[2];
            myRoom->femaleItems[idx].part = g_MyRoomRows[2].part;
            myRoom->femaleItems[idx].part2 = g_MyRoomRows[2].part2;
            myRoom->femaleItems[idx].part3 = g_MyRoomRows[2].part3;
            myRoom->femaleItems[idx].offsetY = y;
            myRoom->femaleItems[idx].costumeId = 0x22;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 3)) {
            myRoom->femaleItems[idx].textId = id1;
            myRoom->femaleItems[idx].helpTextId = id2;
            myRoom->femaleItems[idx].name = g_MyRoomFontParts[3];
            myRoom->femaleItems[idx].part = g_MyRoomRows[3].part;
            myRoom->femaleItems[idx].part2 = g_MyRoomRows[3].part2;
            myRoom->femaleItems[idx].part3 = g_MyRoomRows[3].part3;
            myRoom->femaleItems[idx].offsetY = y;
            myRoom->femaleItems[idx].costumeId = 0x23;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 4)) {
            myRoom->femaleItems[idx].textId = id1;
            myRoom->femaleItems[idx].helpTextId = id2;
            myRoom->femaleItems[idx].name = g_MyRoomFontParts[4];
            myRoom->femaleItems[idx].part = g_MyRoomRows[4].part;
            myRoom->femaleItems[idx].part2 = g_MyRoomRows[4].part2;
            myRoom->femaleItems[idx].part3 = g_MyRoomRows[4].part3;
            myRoom->femaleItems[idx].offsetY = y;
            myRoom->femaleItems[idx].costumeId = 0x24;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
    }
    myRoom->femaleItems[idx].textId = id1;
    myRoom->femaleItems[idx].helpTextId = id2;
    myRoom->femaleItems[idx].name = g_MyRoomFontParts[5];
    myRoom->femaleItems[idx].part = g_MyRoomRows[5].part;
    myRoom->femaleItems[idx].part2 = g_MyRoomRows[5].part2;
    myRoom->femaleItems[idx].part3 = g_MyRoomRows[5].part3;
    myRoom->femaleItems[idx].offsetY = y;
    myRoom->femaleItems[idx].costumeId = 0x25;
    myRoom->femaleItemCount = idx + 1;
}

struct Cur {
    int cursor, nextCursor, glassColumn, glassRow, legColumn, legRow;
};

void MyRoom_DrawPage10(MyRoom *myRoom)
{
    Cur *cursor = ((Cur *)&myRoom->param);
    for (unsigned i = 0; i < 12; i++) {
        const char *txt = (const char *)Chunk_Find((int *)&myRoom->file, i + 110);
        if (txt) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(
                &myRoom->background, Layout_FindPart(&myRoom->background, g_MyRoomPickerFontParts[i]), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, g_MyRoomPickerFontParts[i]);
            int sel = 0;
            if (myRoom->glassPickerActive)
                sel = cursor->glassColumn * 6 + cursor->glassRow;
            else if (myRoom->legPickerActive)
                sel = cursor->legColumn * 6 + cursor->legRow;
            bool off = false;
            int r = (int)Actor_FindById(g_Save.playerId);
            if (r) {
                switch (myRoom->mode) {
                case 6:
                    if (i + 1 == Actor_GetGlassColorId((Actor *)r))
                        off = true;
                    break;
                case 10:
                case 8:
                    if (i + 1 == Actor_GetLegColorId((Actor *)r))
                        off = true;
                    break;
                }
            }
            if (off) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            } else if (i == sel) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
                MyRoom_HighlightPart(myRoom, (const char *)g_MyRoomPickerColorParts[i], false);
            }
            if (i == sel) {
                const char *txt2 = (const char *)Chunk_Find((int *)&myRoom->file, i + 1110);
                if (txt2) {
                    Vec2Zero pos2;
                    LayoutColor col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, "help01"), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, "help01");
                    Layout_DrawText(&myRoom->background, (const Vec2 *)&pos2,
                        (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale), txt2, col2.word, 0x10, 3);
                }
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                txt, col.word, 0x10, 3);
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
StateOf<MyRoomParam> *MyRoomState_Ctor(StateOf<MyRoomParam> *s)
{
    s->state.current = MyRoom_NoState_method;
    s->state.previous = MyRoom_NoState_method;
    s->state.phase = 0;
    s->params.cursor = 0;
    s->params.nextCursor = 0;
    s->params.glassColumn = 0;
    s->params.glassRow = 0;
    s->params.legColumn = 0;
    s->params.legRow = 0;
    s->params.finished = 0;
    return s;
}
}

void MyRoomState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void MyRoom_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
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
        FileBuf_Dtor((int)&room->file, 2);
        Layout_Dtor(&room->popup, 2);
        MyRoomState_Dtor(&room->state, 2);
        Layout_Delete(&room->main, 2);
        Layout_Delete(&room->background, 2);
        Task_Dtor((Task *)room, 0);
        if (flags & 1)
            Mem_Free(room);
    }
}

void *MyRoomItem_Ctor(void *memory)
{
    MyRoomItem *item = (MyRoomItem *)memory;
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
        Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part, 0);
        Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part2, 0);
        Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part3, 0);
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
    if (MyRoom_IsState((ScreenState *)&myRoom->state, (*(const ScreenStateFunc *)&MyRoom_UpdateOpen_method)) ||
        MyRoom_IsState((ScreenState *)&myRoom->state, MyRoom_UpdateSelect_method) ||
        MyRoom_IsState((ScreenState *)&myRoom->state, MyRoom_StartOpen_method)) {
        if (myRoom->glassPickerActive == 1) {
            Vec2WAView p(off.glassColumn * 145.0f, off.glassRow * 21.0f);
            Layout_SetPartOffsetNamed(&myRoom->background, ("list_add"), (const Vec2 *)&p);
        } else if (myRoom->legPickerActive == 1) {
            Vec2WAView p(off.legColumn * 145.0f, off.legRow * 21.0f);
            Layout_SetPartOffsetNamed(&myRoom->background, ("list_add"), (const Vec2 *)&p);
        } else {
            Vec2WAView p(0.0f, off.cursor * 21.0f);
            Layout_SetPartOffsetNamed(&myRoom->background, ("list_add"), (const Vec2 *)&p);
        }
        for (unsigned int i = 0; i < 6; i++) {
            Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part, 1);
            Layout_ResetPartOffsetNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part);
            Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part2, 1);
            Layout_ResetPartOffsetNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part2);
            Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part3, 1);
            Layout_ResetPartOffsetNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part3);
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
    Layout_Update((Layout *)&myRoom->main);
    MenuIndicator_Update((Layout *)&myRoom->popup);
    if (off.finished == 1)
        MyRoom_Detach();
}
