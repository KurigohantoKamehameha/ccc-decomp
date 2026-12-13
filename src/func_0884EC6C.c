typedef struct {
    char pad00[0xDC];
    int state;
} Battle;

extern void func_0884ED5C(Battle *);
extern void func_0884ED8C(Battle *);
extern void func_0884EDB8(Battle *);
extern void func_08834DAC(Battle *);
extern void func_0884EDC0(Battle *);
extern void func_0884EDC8(Battle *);
extern void func_0884EDD0(Battle *);
extern void func_0884EDD8(Battle *);
extern void func_0884EDE0(Battle *);

void func_0884EC6C(Battle *battle)
{
    switch (battle->state) {
    case 0:
        return;
    case 1:
        func_0884ED5C(battle);
        return;
    case 2:
        func_0884ED8C(battle);
        return;
    case 3:
        func_0884EDB8(battle);
        return;
    case 4:
        func_08834DAC(battle);
        return;
    case 5:
        func_0884EDC0(battle);
        return;
    case 6:
        func_0884EDC8(battle);
        return;
    case 7:
        func_0884EDD0(battle);
        return;
    case 8:
        func_0884EDD8(battle);
        return;
    case 9:
        func_0884EDE0(battle);
        break;
    }
}
