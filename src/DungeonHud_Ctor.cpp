#include "game/vec.h"
#include "game/panel_surface.h"
#include "game/file_buf_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/surface_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/libc_funcs.h"
#include "game/task_funcs.h"
#include "game/dungeon_hud_globals.h"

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

extern "C" {
void __vec_new(void *, int, int, void (*)(void *));
}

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
