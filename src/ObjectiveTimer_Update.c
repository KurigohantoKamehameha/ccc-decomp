extern int D_08A2B630;
extern int D_08A2B634;
extern int D_08A2B638;
int ObjectiveTimer_IsPlayerMoving(void);
void Field_ShowObjective(void);
int func_088939A8(void);
void func_08893A0C(int);
void ObjectiveTimer_Update(void) {
    switch (D_08A2B630) {
    case 0:
        D_08A2B630 = 1;
        break;
    case 1:
        D_08A2B634 = 0;
        D_08A2B638 = 0x3C;
        D_08A2B630 = 2;
        break;
    case 2:
        if (ObjectiveTimer_IsPlayerMoving()) {
            D_08A2B630 = 1;
            break;
        }
        if (D_08A2B634 <= D_08A2B638) {
            D_08A2B634++;
            break;
        }
        Field_ShowObjective();
        break;
    case 3:
        if (ObjectiveTimer_IsPlayerMoving()) {
            func_08893A0C(func_088939A8());
            D_08A2B634 = 0;
            D_08A2B638 = 0x1E;
            D_08A2B630 = 4;
        }
        break;
    case 4:
        if (D_08A2B634 <= D_08A2B638) {
            D_08A2B634++;
            break;
        }
        D_08A2B634 = 0;
        D_08A2B638 = 0;
        D_08A2B630 = 5;
        break;
    case 5:
        D_08A2B630 = 1;
        break;
    case 6:
        D_08A2B634 = 0;
        D_08A2B638 = 0x5A;
        D_08A2B630 = 7;
        break;
    case 7:
        if (D_08A2B634 <= D_08A2B638) {
            D_08A2B634++;
            break;
        }
        {
            int x = func_088939A8();
            if (x) {
                func_08893A0C(x);
            }
            D_08A2B634 = 0;
            D_08A2B638 = 0;
            D_08A2B630 = 1;
        }
        break;
    }
}
