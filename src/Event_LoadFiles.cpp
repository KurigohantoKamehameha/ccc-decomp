#include "game/funcs.h"
#include "game/protos.h"
#include "game/event_res.h"
#include "game/event_file.h"

extern "C" {
extern void *g_Sound;
extern char D_089BD888[];
unsigned int strlen(const char *);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int sprintf(char *, const char *, ...);
void Path_GetFileName(char *, char *);
void EventRes_AddPak(EventRes *, EventLoadList *, int);
void EventRes_AddModel(EventRes *, char *, int);
void EventRes_AddPicture(EventRes *, char *, int);
void EventRes_AddTexture(EventRes *, char *, int);
void EventRes_AddMotion(EventRes *, char *, int);
void EventRes_AddEffectFile(EventRes *, char *, int);
void EventRes_AddSoundBank(EventRes *, char *, int);
void EventRes_AddCamBank(EventRes *, char *, int);
void EventRes_AddActor(EventRes *, int, int, int);
void EventRes_CopyName(EventRes *, EventFile *, EventFile *);
void EventRes_ClearName(EventRes *, EventFile *);

void Event_LoadFiles(EventRes *eventRes)
{
    char name[256];
    char base[256];
    char path[256];
    int i;
    for (i = 0; i < 15; i++) {
        int key, j;
        EventLoadCmd *c;
        EventLoadList *f;
        if (!strlen(eventRes->files[i].name))
            continue;
        if (eventRes->files[i].deferred == 1) {
            for (j = 0; j < 15; j++) {
                if (!strlen(eventRes->files2[j].name)) {
                    EventRes_CopyName(eventRes, &eventRes->files2[j], &eventRes->files[i]);
                    break;
                }
            }
            EventRes_ClearName(eventRes, &eventRes->files[i]);
            continue;
        }
        memset(name, 0, 0xFF);
        memset(base, 0, 0xFF);
        memset(path, 0, 0xFF);
        memcpy(name, eventRes->files[i].name, strlen(eventRes->files[i].name) + 1);
        Path_GetFileName(name, base);
        Path_StripExt(base, base);
        sprintf(path, D_089BD888, base);
        key = eventRes->files[i].id;
        f = (EventLoadList *)File_Load(path, 0, 0, -1, 0, 0);
        if (!f)
            continue;
        EventRes_AddPak(eventRes, f, key);
        c = f->cmds;
        for (j = 0; j < f->count; j++, c++) {
            if (!c)
                continue;
            switch (c->type) {
            case 0:
                EventRes_AddModel(eventRes, c->data, key);
                break;
            case 2:
                EventRes_AddPicture(eventRes, c->data, key);
                break;
            case 1:
                EventRes_AddTexture(eventRes, c->data, key);
                break;
            case 3:
                EventRes_AddMotion(eventRes, c->data, key);
                break;
            case 4:
                EventRes_AddEffectFile(eventRes, c->data, key);
                break;
            case 5:
                if (g_Sound)
                    EventRes_AddSoundBank(eventRes, c->data, key);
                break;
            case 6:
                EventRes_AddCamBank(eventRes, c->data, key);
                break;
            case 7:
                if (eventRes->ready)
                    EventRes_AddActor(eventRes, c->charaId, c->variant, key);
                break;
            }
        }
        for (j = 0; j < 15; j++) {
            if (!strlen(eventRes->files2[j].name)) {
                EventRes_CopyName(eventRes, &eventRes->files2[j], &eventRes->files[i]);
                break;
            }
        }
        EventRes_ClearName(eventRes, &eventRes->files[i]);
    }
}
}
