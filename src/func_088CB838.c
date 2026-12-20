typedef struct S { char p[0x48]; void *f48; char p4C[0xB0 - 0x4C]; void *fB0; int fB4, fB8; } S;
extern void *D_08A29524;
extern void func_0896A864(int);
extern void func_089686DC(int);
extern void func_0890F1EC(void *, unsigned char);
extern void *Select_GetCurrentArea(void *);
extern void Select_PositionCursor(void *, int);
int func_088CB838(void)
{
    if (!D_08A29524) return 0;
    func_0896A864(0);
    func_089686DC(2);
    func_0890F1EC(D_08A29524, 1);
    ((S *)D_08A29524)->f48 = 0;
    ((S *)D_08A29524)->fB0 = Select_GetCurrentArea(D_08A29524);
    ((S *)D_08A29524)->fB4 = 0;
    ((S *)D_08A29524)->fB8 = 0;
    Select_PositionCursor(D_08A29524, 0);
    return 1;
}
