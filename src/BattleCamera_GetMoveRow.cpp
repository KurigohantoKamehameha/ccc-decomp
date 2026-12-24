struct BattleUnit;
extern "C" {
int Chara_GetKind(int);

typedef struct O {
    char pad[0x18];
    int kind;
} O;

int BattleCamera_GetMoveRow(BattleUnit *battleUnit, BattleUnit *battleUnit2)
{
    int r = 2;
    if (Chara_GetKind(*((int *)battleUnit2)) == 1)
        r = 0;
    {
        int v = r;
        if ((O *)battleUnit) {
            if (((O *)battleUnit)->kind == 0x12 || ((O *)battleUnit)->kind == 0x14)
                v = r + 1;
        }
        return v;
    }
}
}
