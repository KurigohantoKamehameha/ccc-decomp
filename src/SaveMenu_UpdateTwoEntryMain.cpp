#include "game/layout.h"

struct Info { int a, b; unsigned char c, d; Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d) {} };
struct Dlg { char p[0x48]; void *saveTask; };
struct S { char p[0x50]; char lay[0xFC]; char seq[0x10]; unsigned int state; Info info; char q[0x134]; int mode, f2A4, entryCount, f2AC, resumeArea, resumeEntry; };
extern "C" {
extern const char SaveMenu_UpdateClose_method[1], SaveMenu_Unload_method[1]; extern Dlg *g_SystemDialog;
void SaveMenu_SetParam(void *, Info *); void SaveMenu_SetPhase(void *, int); void SaveMenu_SetState(void *, const char *, int); void SaveMenu_MoveCursorPart(S *); int SaveMenu_GetDecideMotion(S *); int MenuInput_IsCirclePressed(int); int MenuInput_IsCrossPressed(int); int MenuInput_SelectUpDownWrap(Info *, int, int);
void Layout_PlayMotion(void *, int, bool, bool); int Layout_IsMotionStop(void *); void Layout_ResetParts(void *); void SaveDialogTask_Request(void *, int); int SystemDialog_IsBusy(Dlg *); int Se_Play(int); void SaveData_SetIsClearData(int); void Save_SetResumePoint(int, int, int); int Layout_IsMotionStopAt(void *, int);
void SaveMenu_UpdateTwoEntryMain(S *s)
{
    int m9 = 0;
    switch (s->state)
    {
    case 0:
        {
            Info i = s->info;
            i.c = 1;
            SaveMenu_SetParam(s->seq, &i);
            SaveMenu_MoveCursorPart(s);
            SaveMenu_SetPhase(s->seq, 1);
            break;
        }
    case 1:
        {
            Info i = s->info;
            if (MenuInput_IsCirclePressed(-1))
            {
                switch (i.a)
                {
                case 1:
                    int m1 = SaveMenu_GetDecideMotion(s);
                    Layout_PlayMotion(s->lay, m1, 1, 0);
                    SaveMenu_SetPhase(s->seq, 4);
                    SaveDialogTask_Request(g_SystemDialog->saveTask, 2);
                    Se_Play(3);
                    break;
                case 0:
                    {
                        SaveMenu_SetPhase(s->seq, 2);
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
                        Layout_PlayMotion(s->lay, m2, 1, 0);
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
                    i.c = 0;
                    SaveMenu_SetState(s->seq, SaveMenu_UpdateClose_method, 0);
                    Se_Play(5);
                }
                else
                    if (MenuInput_SelectUpDownWrap(&i, s->entryCount, 0))
                    {
                        if (0 == i.a)
                        {
                            Layout_PlayMotion(s->lay, 2, 1, 0);
                            Layout_ResetParts(s->lay);
                        }
                        else
                            if (i.a == 1)
                            {
                                Layout_PlayMotion(s->lay, 1, 1, 0);
                                Layout_ResetParts(s->lay);
                            }
                    }
            SaveMenu_SetParam(s->seq, &i);
            SaveMenu_MoveCursorPart(s);
            break;
        }
    case 2:
        if (!SystemDialog_IsBusy(g_SystemDialog))
        {
            int z_m3 = SaveMenu_GetDecideMotion(s);
            Layout_PlayMotion(s->lay, z_m3, 1, 1);
            SaveMenu_SetPhase(s->seq, 3);
        }
        break;
    case 3:
        {
            m9 = SaveMenu_GetDecideMotion(s);
            if (Layout_IsMotionStopAt(s->lay, m9) == 1)
                SaveMenu_SetPhase(s->seq, 1);
        }
        break;
    case 4:
        if (!SystemDialog_IsBusy(g_SystemDialog))
        {
            int m4 = SaveMenu_GetDecideMotion(s);
            Layout_PlayMotion(s->lay, m4, 1, 1);
            SaveMenu_SetPhase(s->seq, 5);
        }
        break;
    case 5:
        if (Layout_IsMotionStop(s->lay))
            SaveMenu_SetPhase(s->seq, 1);
        break;
    case 6:
        if (1 == Layout_IsMotionStop(s->lay))
            SaveMenu_SetState(s->seq, SaveMenu_Unload_method, 0);
        break;
    }
}
}
