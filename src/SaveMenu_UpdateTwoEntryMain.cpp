#include "game/layout.h"
#include "game/save_menu.h"
struct Dlg { char p[0x48]; void *saveTask; };

extern "C" {
extern const char SaveMenu_UpdateClose_method[1], SaveMenu_Unload_method[1]; extern Dlg *g_SystemDialog;
void SaveMenu_SetParam(void *, SaveMenuParams *); void SaveMenu_SetPhase(void *, int); void SaveMenu_SetState(void *, const char *, int); void SaveMenu_MoveCursorPart(SaveMenu *); int SaveMenu_GetDecideMotion(SaveMenu *); int MenuInput_IsCirclePressed(int); int MenuInput_IsCrossPressed(int); int MenuInput_SelectUpDownWrap(SaveMenuParams *, int, int);
void Layout_PlayMotion(void *, int, bool, bool); int Layout_IsMotionStop(void *); void Layout_ResetParts(void *); void SaveDialogTask_Request(void *, int); int SystemDialog_IsBusy(Dlg *); int Se_Play(int); void SaveData_SetIsClearData(int); void Save_SetResumePoint(int, int, int); int Layout_IsMotionStopAt(void *, int);
void SaveMenu_UpdateTwoEntryMain(SaveMenu *s)
{
    int m9 = 0;
    switch (s->state.phase)
    {
    case 0:
        {
            SaveMenuParams i = s->params;
            i.initialized = 1;
            SaveMenu_SetParam(&s->state, &i);
            SaveMenu_MoveCursorPart(s);
            SaveMenu_SetPhase(&s->state, 1);
            break;
        }
    case 1:
        {
            SaveMenuParams i = s->params;
            if (MenuInput_IsCirclePressed(-1))
            {
                switch (i.cursor)
                {
                case 1:
                    int m1 = SaveMenu_GetDecideMotion(s);
                    Layout_PlayMotion(&s->layout, m1, 1, 0);
                    SaveMenu_SetPhase(&s->state, 4);
                    SaveDialogTask_Request(g_SystemDialog->saveTask, 2);
                    Se_Play(3);
                    break;
                case 0:
                    {
                        SaveMenu_SetPhase(&s->state, 2);
                        int eqzqk = s->mode;
                        int m = 1;
                        int three = 3;
                        if (2 == eqzqk)
                            m = 0;
                        else
                            if (three == eqzqk)
                            {
                                int yv7743 = 2;
                                m = yv7743;
                                SaveData_SetIsClearData(1);
                            }
                        int m2 = SaveMenu_GetDecideMotion(s);
                        Layout_PlayMotion(&s->layout, m2, 1, 0);
                        Se_Play(3);
                        Save_SetResumePoint(m, s->resumeArea, s->resumeEntry);
                        SaveDialogTask_Request(g_SystemDialog->saveTask, 0);
                        SaveData_SetIsClearData(0);
                        break;
                    }
                }
            }
            else
                if (MenuInput_IsCrossPressed(0))
                {
                    i.initialized = 0;
                    SaveMenu_SetState(&s->state, SaveMenu_UpdateClose_method, 0);
                    Se_Play(5);
                }
                else
                    if (MenuInput_SelectUpDownWrap(&i, s->entryCount, 0))
                    {
                        if (0 == i.cursor)
                        {
                            Layout_PlayMotion(&s->layout, 2, 1, 0);
                            Layout_ResetParts(&s->layout);
                        }
                        else
                            if (i.cursor == 1)
                            {
                                Layout_PlayMotion(&s->layout, 1, 1, 0);
                                Layout_ResetParts(&s->layout);
                            }
                    }
            SaveMenu_SetParam(&s->state, &i);
            SaveMenu_MoveCursorPart(s);
            break;
        }
    case 2:
        if (!SystemDialog_IsBusy(g_SystemDialog))
        {
            int z_m3 = SaveMenu_GetDecideMotion(s);
            Layout_PlayMotion(&s->layout, z_m3, 1, 1);
            SaveMenu_SetPhase(&s->state, 3);
        }
        break;
    case 3:
        {
            m9 = SaveMenu_GetDecideMotion(s);
            if (Layout_IsMotionStopAt(&s->layout, m9) == 1)
                SaveMenu_SetPhase(&s->state, 1);
        }
        break;
    case 4:
        if (!SystemDialog_IsBusy(g_SystemDialog))
        {
            int m4 = SaveMenu_GetDecideMotion(s);
            Layout_PlayMotion(&s->layout, m4, 1, 1);
            SaveMenu_SetPhase(&s->state, 5);
        }
        break;
    case 5:
        if (Layout_IsMotionStop(&s->layout))
            SaveMenu_SetPhase(&s->state, 1);
        break;
    case 6:
        if (1 == Layout_IsMotionStop(&s->layout))
            SaveMenu_SetState(&s->state, SaveMenu_Unload_method, 0);
        break;
    }
}
}
