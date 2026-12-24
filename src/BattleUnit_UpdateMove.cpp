struct BattleUnit;
extern "C" {

int CharaId_HasAdvanceCam(int);
int CharaId_HasReturnCam(int);
int BattleUnit_StepMove(void *, int, int);

void BattleUnit_UpdateMove(BattleUnit *unit)
{
    long long new_var;
    int temp_a0;
    temp_a0 = *((int *)(((signed char *)unit) + 0x50));
    switch (temp_a0) {
    case 1:
        if (CharaId_HasAdvanceCam(*((int *)(((signed char *)unit) + 0x18))) == 0) {
            BattleUnit_StepMove(unit, 0, *((int *)(((signed char *)unit) + 0xC4)));
            return;
        }
        new_var = *((int *)(((signed char *)unit) + 0x50));
        return;
        temp_a0 = new_var;

    case 2:
        if (CharaId_HasReturnCam(*((int *)(((signed char *)unit) + 0x18))) == 0) {
            BattleUnit_StepMove(unit, 0, *((int *)(((signed char *)unit) + 0xC4)));
        }
        break;
    }
}
}
