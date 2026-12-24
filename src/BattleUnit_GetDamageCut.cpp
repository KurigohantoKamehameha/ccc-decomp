extern "C" {
typedef struct Actor Actor;

typedef struct Contributions
{
    int count;
    int values[2];
    int sources[2];
} Contributions;

extern int BattleUnit_GetEffects(Actor *, int *, int *, int, int);

int BattleUnit_GetDamageCut(Actor *actor)
{
    Contributions firstGroup;
    int first = 0;
    firstGroup.count = 0;
    int firstSlot = 0;
    do {
        firstGroup.sources[firstSlot] = 0;
        firstGroup.values[firstSlot] = 0;
        ++firstSlot;
    } while (firstSlot < 2);
    firstGroup.count = BattleUnit_GetEffects(actor, firstGroup.values, firstGroup.sources, 0, 0x16);
    int firstIndex = 0;
    if (firstIndex < firstGroup.count) {
        do {
            first += firstGroup.values[firstIndex];
            ++firstIndex;
        } while (firstIndex < firstGroup.count);
    }

    Contributions secondGroup;
    int second = 0;
    secondGroup.count = 0;
    int secondSlot = 0;
    do {
        secondGroup.sources[secondSlot] = 0;
        secondGroup.values[secondSlot] = 0;
        ++secondSlot;
    } while (secondSlot < 2);
    secondGroup.count = BattleUnit_GetEffects(actor, secondGroup.values, secondGroup.sources, 0, 0x17);
    int secondIndex = 0;
    if (secondIndex < secondGroup.count) {
        do {
            second += secondGroup.values[secondIndex];
            ++secondIndex;
        } while (secondIndex < secondGroup.count);
    }
    return first + second;
}
}
