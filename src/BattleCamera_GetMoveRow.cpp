extern "C" {
int Chara_GetKind(int);

typedef struct O {
    char pad[0x18];
    int kind;
} O;

int BattleCamera_GetMoveRow(O *o, int *p)
{
    int r = 2;
    if (Chara_GetKind(*p) == 1)
        r = 0;
    {
        int v = r;
        if (o) {
            if (o->kind == 0x12 || o->kind == 0x14)
                v = r + 1;
        }
        return v;
    }
}
}
