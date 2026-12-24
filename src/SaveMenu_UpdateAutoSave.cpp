#include "game/funcs.h"
#include "game/save_menu.h"

extern "C" {
typedef struct Resource
{
    char pad[0x48];
    char *task;
} Resource;

extern Resource *g_SystemDialog;
extern const char SaveMenu_Finish_method[1];
extern void SaveMenu_SetPhase(void *, int);
extern void SaveDialogTask_Request(void *, int);
extern int SystemDialog_IsBusy(Resource *);
extern int SaveDialog_GetResult(void *, void *);
extern void SaveMenu_SetState(void *, const char *, void *);

void SaveMenu_UpdateAutoSave(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        SaveMenu_SetPhase(((char *)&menu->state), 1);
        SaveDialogTask_Request(g_SystemDialog->task, 3);
        break;
    case 1:
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
            if (!SaveDialog_GetResult(g_SystemDialog->task + 0x48, 0))
                Flag_Set(0x7B, 1);
            SaveMenu_SetPhase(((char *)&menu->state), 2);
        }
        break;
    case 2:
        SaveMenu_SetState(((char *)&menu->state), SaveMenu_Finish_method, 0);
        break;
    }
}
}
