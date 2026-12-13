typedef struct BattleScript BattleScript;
extern int func_08846B20(BattleScript *, int);

int func_0884270C(BattleScript *battle, int action)
{
    int result = -1;
    int script = result;
    switch (action) {
    case 9: script = 5; break;
    case 10: script = 6; break;
    case 11: script = 7; break;
    case 12: script = 0; break;
    case 13: script = 1; break;
    case 14: script = 2; break;
    case 15: script = 8; break;
    case 16: script = 9; break;
    case 17: script = 10; break;
    case 18: script = 3; break;
    case 19: script = 4; break;
    }
    if (script != -1) {
        result = func_08846B20(battle, script);
    }
    return result;
}
