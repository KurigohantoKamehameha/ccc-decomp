#include "game/funcs.h"
#include "game/protos.h"
typedef struct EventName {
    char name[128];
    unsigned char f80;
    int f84;
} EventName;
typedef struct Mgr {
    EventName a[15];
    EventName b[15];
    char pFF0[0x2CF8 - 0xFF0];
    unsigned char ready;
} Mgr;
typedef struct Cmd { int type; char data[0x3C]; int f40; int f44; } Cmd;
typedef struct File { int count; char p4[0xC]; Cmd cmds[1]; } File;
extern void *g_Sound;
extern char D_089BD888[];
unsigned int strlen(const char *);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int sprintf(char *, const char *, ...);
void Path_GetFileName(char *, char *);
void EventRes_AddPak(Mgr *, File *, int);
void EventRes_AddModel(Mgr *, char *, int);
void EventRes_AddPicture(Mgr *, char *, int);
void EventRes_AddTexture(Mgr *, char *, int);
void EventRes_AddMotion(Mgr *, char *, int);
void EventRes_AddEffectFile(Mgr *, char *, int);
void EventRes_AddSoundBank(Mgr *, char *, int);
void EventRes_AddCamBank(Mgr *, char *, int);
void EventRes_AddActor(Mgr *, int, int, int);
void EventRes_CopyName(Mgr *, EventName *, EventName *);
void EventRes_ClearName(Mgr *, EventName *);
void Event_LoadFiles(Mgr *m)
{
    char name[256];
    char base[256];
    char path[256];
    int i;
    for (i = 0; i < 15; i++) {
        int key, j;
        Cmd *c;
        File *f;
        if (!strlen(m->a[i].name)) continue;
        if (m->a[i].f80 == 1) {
            for (j = 0; j < 15; j++) {
                if (!strlen(m->b[j].name)) {
                    EventRes_CopyName(m, &m->b[j], &m->a[i]);
                    break;
                }
            }
            EventRes_ClearName(m, &m->a[i]);
            continue;
        }
        memset(name, 0, 0xFF);
        memset(base, 0, 0xFF);
        memset(path, 0, 0xFF);
        memcpy(name, m->a[i].name, strlen(m->a[i].name) + 1);
        Path_GetFileName(name, base);
        Path_StripExt(base, base);
        sprintf(path, D_089BD888, base);
        key = m->a[i].f84;
        f = File_Load(path, 0, 0, -1, 0, 0);
        if (!f) continue;
        EventRes_AddPak(m, f, key);
        c = f->cmds;
        for (j = 0; j < f->count; j++, c++) {
            if (!c) continue;
            switch (c->type) {
            case 0:
                EventRes_AddModel(m, c->data, key);
                break;
            case 2:
                EventRes_AddPicture(m, c->data, key);
                break;
            case 1:
                EventRes_AddTexture(m, c->data, key);
                break;
            case 3:
                EventRes_AddMotion(m, c->data, key);
                break;
            case 4:
                EventRes_AddEffectFile(m, c->data, key);
                break;
            case 5:
                if (g_Sound) EventRes_AddSoundBank(m, c->data, key);
                break;
            case 6:
                EventRes_AddCamBank(m, c->data, key);
                break;
            case 7:
                if (m->ready) EventRes_AddActor(m, c->f40, c->f44, key);
                break;
            }
        }
        for (j = 0; j < 15; j++) {
            if (!strlen(m->b[j].name)) {
                EventRes_CopyName(m, &m->b[j], &m->a[i]);
                break;
            }
        }
        EventRes_ClearName(m, &m->a[i]);
    }
}
