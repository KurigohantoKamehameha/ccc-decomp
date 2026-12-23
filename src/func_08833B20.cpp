extern "C" int func_08833A50(int);
extern "C" int func_088339E8(int);
extern "C" int func_088337EC(int);
extern "C" int Save_GetDifficulty(void);
struct Rank { int value; };
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
static inline int AdjustRank(int value, int skipBonus, int maximum)
{
    if (!skipBonus && !Save_GetDifficulty() && value > 0 && value < 9)
        value++;
    return Clamp(value, 0, maximum);
}
extern "C" int func_08833B20(int source, int kind, int alternate, int maximum, int skipBonus)
{
    int r;
    int id = kind;
    switch (kind) {
    case 34: case 35: case 36: case 37: case 39: case 40: case 41:
        if (alternate >= 0)
            id = alternate;
        r = AdjustRank(func_08833A50(id), skipBonus, maximum);
        break;
    case 61: case 66: case 71: case 76: case 81: case 86: case 91: case 96: case 101: case 106:
    case 111: case 116: case 121: case 126: case 131: case 136: case 141: case 146: case 151:
        r = AdjustRank(func_088339E8(source), skipBonus, 9);
        break;
    default:
        r = AdjustRank(func_088337EC(source), skipBonus, 9);
        break;
    }
    Rank rank;
    rank.value = r;
    return rank.value;
}
