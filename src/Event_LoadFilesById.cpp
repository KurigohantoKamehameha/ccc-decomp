#include "game/event_res.h"
#include "game/event_file.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/path_funcs.h"

extern "C" {
extern void *g_Sound;
extern char D_089BD888[];
void EventRes_AddModel(EventRes *, char *, int);

void Event_LoadFilesById(EventRes *eventRes, int id)
{
    char name[128];
    char base[128];
    char path[128];
    int i;
    for (i = 0; i < 15; i++) {
        int key, j;
        EventLoadCmd *c;
        EventLoadList *f;
        if (!strlen(eventRes->files2[i].name))
            continue;
        if (eventRes->files2[i].id != id)
            continue;
        memset(name, 0, sizeof(name));
        memset(base, 0, sizeof(base));
        memset(path, 0, sizeof(path));
        memcpy(name, eventRes->files2[i].name, strlen(eventRes->files2[i].name) + 1);
        Path_GetFileName(name, base);
        Path_StripExt(base, base);
        sprintf(path, D_089BD888, base);
        key = eventRes->files2[i].id;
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
                EventRes_AddTexture(eventRes, (unsigned int)c->data, key);
                break;
            case 3:
                EventRes_AddMotion(eventRes, c->data, key);
                break;
            case 4:
                EventRes_AddEffectFile(eventRes, c->data, key);
                break;
            case 5:
                if (g_Sound)
                    EventRes_AddSoundBank(eventRes, (int)c->data, key);
                break;
            case 6:
                EventRes_AddCamBank(eventRes, (int)c->data, key);
                break;
            case 7:
                if (eventRes->ready)
                    EventRes_AddActor(eventRes, c->charaId, c->variant, key);
                break;
            }
        }
        return;
    }
}
}
