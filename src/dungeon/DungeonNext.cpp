#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dungeon_next.h"
#include "game/dungeon_next_funcs.h"
#include "game/dungeon_next_globals.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {
struct PartImage {
    REF(const char) part;
    int image;
};

extern PartImage g_DungeonNextParts[2];
extern char s_interface_dungeon_i_dun_next_dat[UNSIZED], s_interface_dungeon_msg_bin[UNSIZED];
}

bool DungeonNext_Create(void)
{
    if (!g_DungeonNext) {
        struct DungeonNext *dungeonNext = 0;
        struct DungeonNext *created = (struct DungeonNext *)Mem_New(0xD0);
        if (created) {
            DungeonNext_Ctor(created);
            dungeonNext = created;
        }
        g_DungeonNext = dungeonNext;
    }
    return g_DungeonNext != 0;
}

Addr DungeonNext_Get(void)
{
    return (Addr)g_DungeonNext;
}

void DungeonNext_Show(DungeonNext *next)
{
    Layout *layout = &next->layout;
    Layout_ClearFlags(layout, g_LayoutHidden);
    Layout_PlayMotion(layout, 0x12, 1, 0);
    next->visible = 1;
}

void DungeonNext_Hide(DungeonNext *next)
{
    Layout_PlayMotion(&next->layout, 0x13, 1, 0);
    next->visible = 0;
}

unsigned char DungeonNext_IsShown(DungeonNext *next)
{
    return next->visible;
}

void DungeonNext_Update(DungeonNext *dungeonNext)
{
    Layout *layout = &dungeonNext->layout;
    if (!Layout_HasFlags(layout, g_LayoutHidden)) {
        if (dungeonNext->layout.motion == 0x13 && Layout_IsMotionStop(layout)) {
            Layout_SetFlags(layout, g_LayoutHidden);
            return;
        }
        Layout_Update(layout);
    }
}

Addr DungeonNext_Ctor(DungeonNext *dungeonNext)
{
    Task_Ctor((Task *)dungeonNext, 0);
    dungeonNext->vtable = DungeonNext_vtable;
    Layout *layout = &dungeonNext->layout;
    Layout_Init(layout);
    dungeonNext->textData = 0;
    dungeonNext->textSize = 0;
    FileBuf_Ctor(&dungeonNext->text);
    dungeonNext->visible = 0;
    if (!LayoutRes_Load(s_interface_dungeon_i_dun_next_dat, 0x4E, (int)1) ||
        !FileRef_Load(
            (Addr)s_interface_dungeon_msg_bin, (FileRef *)&dungeonNext->textData, (Addr)&dungeonNext->textSize))
        return (Addr)dungeonNext;
    FileRef_Set((PopupDialog *)&dungeonNext->text, (Addr)dungeonNext->textData, dungeonNext->textSize);
    Layout_Setup(layout, 0x4E, 0, 0x10, 1, 1);
    for (unsigned int i = 0; i < 2; i++)
        Layout_SetPartNamed(layout, g_DungeonNextParts[i].part, g_DungeonNextParts[i].image);
    Layout_SetFlags(layout, g_LayoutHidden);
    Task_AddChild(g_RootTask, (Task *)dungeonNext);
    Task_SetPriority((Task *)dungeonNext, 7);
    return (Addr)dungeonNext;
}

void DungeonNext_Dtor(DungeonNext *next, int flags)
{
    if (next) {
        next->vtable = DungeonNext_vtable;
        FileBuf_Release((FileBuffer *)&next->text);
        Layout_Release(&next->layout);
        FileRef_Free((FileRef *)&next->textData);
        LayoutRes_Unload(0x4E);
        FileBuf_Dtor((Addr)&next->text, 2);
        Layout_Delete(&next->layout, 2);
        Task_Dtor((Task *)next, 0);
        if (flags & 1)
            Mem_Free(next);
    }
}
