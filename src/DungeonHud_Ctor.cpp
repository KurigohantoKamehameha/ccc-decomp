#include "game/funcs.h"
#include "game/vec.h"

struct Item {
    Vec2W pos;
    char pad10[0x18];
    int priority;
    char pad2C[0xC];
    int enabled;
    char pad3C[0x14];
    Item();
};
struct Obj {
    char pad0[0x44];
    void *vptr;
    char pad48[8];
    int f50;
    char pad54[0xC];
    Item items[3];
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
extern char DungeonHud_vtable[1];
void __vec_new(void *, int, int, void (*)(void *));
void Surface_Ctor(void *);
void FileBuf_Ctor(void *);
void PopupDialog_CtorEx(void *, int, int);
void *memset(void *, int, int);
void Surface_SetResource(void *, int);
}
extern "C" Obj *DungeonHud_Ctor(Obj *o) {
    unsigned int i;
    Task_Ctor(o, 0);
    o->vptr = DungeonHud_vtable;
    __vec_new(o->items, 3, 0x50, Surface_Ctor);
    FileBuf_Ctor(o->file);
    PopupDialog_CtorEx(o->messagePopup, 0, 1);
    memset(o->minimapFlags, 0, 0xC);
    o->f50 = 0;
    memset(o->logText, -1, 0x1020);
    memset(o->logSpeakers, -1, 0x80);
    memset(o->logFaces, 0, 0x80);
    memset(o->lines, 0, 0x102);
    memset(o->logVoices, -1, 0x80);
    o->flags = 0;
    o->logWrite = 0;
    o->logLineTime = 0;
    o->lineVisible = 0;
    o->logCount = 0;
    o->lineSpeaker = 0;
    o->lineFace = 0;
    o->lineIndex = 0;
    o->lineCount = 0;
    o->lineTime = -1;
    o->lineTimer = -1;
    o->f2734 = -1;
    memset(o->message, 0, 0x1020);
    memset(o->messageIds, -1, 0x80);
    memset(o->currentMessage, 0, 0x81);
    o->currentMessageId = -1;
    o->messageWrite = 0;
    o->messageTimer = 0;
    o->state = 0;
    o->messageCount = 0;
    o->f26A8 = 0;
    o->messageSide = 0;
    o->visible = true;
    for (i = 0; i < 3; i++) {
        Item *it = &o->items[i];
        Vec2W p;
        p.x = 0.0f;
        p.y = 0.0f;
        it->pos = p;
        it->priority = 6;
        Surface_SetResource(it, 0x100014);
        it->enabled = 1;
    }
    return o;
}
