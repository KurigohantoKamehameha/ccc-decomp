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

void Event_LoadFilesById(EventRes *m, int id)
{
    char name[128];
    char base[128];
    char path[128];
    int i;
    for (i = 0; i < 15; i++) {
        int key, j;
        EventLoadCmd *c;
        EventLoadList *f;
        if (!strlen(m->files2[i].name))
            continue;
        if (m->files2[i].id != id)
            continue;
        memset(name, 0, sizeof(name));
        memset(base, 0, sizeof(base));
        memset(path, 0, sizeof(path));
        memcpy(name, m->files2[i].name, strlen(m->files2[i].name) + 1);
        Path_GetFileName(name, base);
        Path_StripExt(base, base);
        sprintf(path, D_089BD888, base);
        key = m->files2[i].id;
        f = (EventLoadList *)File_Load(path, 0, 0, -1, 0, 0);
        if (!f)
            continue;
        EventRes_AddPak(m, f, key);
        c = f->cmds;
        for (j = 0; j < f->count; j++, c++) {
            if (!c)
                continue;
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
                if (g_Sound)
                    EventRes_AddSoundBank(m, c->data, key);
                break;
            case 6:
                EventRes_AddCamBank(m, c->data, key);
                break;
            case 7:
                if (m->ready)
                    EventRes_AddActor(m, c->charaId, c->variant, key);
                break;
            }
        }
        return;
    }
}
}
