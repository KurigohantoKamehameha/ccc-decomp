typedef struct S { char p[0x48]; void *step; char p4C[0xB0 - 0x4C]; void *targetRow; int row, previousRow; } S;
extern void *D_08A29524;
extern void FieldUi_Disable(int);
extern void Field_RunScript(int);
extern void Task_SetEnabled(void *, unsigned char);
extern void *Select_GetCurrentArea(void *);
extern void Select_PositionCursor(void *, int);
int Select_Show(void)
{
    if (!D_08A29524) return 0;
    FieldUi_Disable(0);
    Field_RunScript(2);
    Task_SetEnabled(D_08A29524, 1);
    ((S *)D_08A29524)->step = 0;
    ((S *)D_08A29524)->targetRow = Select_GetCurrentArea(D_08A29524);
    ((S *)D_08A29524)->row = 0;
    ((S *)D_08A29524)->previousRow = 0;
    Select_PositionCursor(D_08A29524, 0);
    return 1;
}
