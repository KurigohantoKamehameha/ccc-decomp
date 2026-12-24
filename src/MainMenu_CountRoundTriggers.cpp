extern "C" {
extern const int g_Round1Triggers[2];
extern const int g_Round2Triggers[2];
extern const int g_Round3Triggers[2];
extern const int g_Round4Triggers[2];
extern const int g_Round5Triggers[2];
extern const int g_Round6Triggers[2];
extern const int g_Round7Triggers[2];

extern int Day_GetNearestRound(void);
extern int MainMenu_CountItem(void *, int, int);

static inline void AddPair(void *context, const int *pair, unsigned int *total)
{
    unsigned int i = 0;
    do {
        int entry = pair[i];
        *total += MainMenu_CountItem(context, entry >> 16, entry & 0xFFFF);
        ++i;
    } while (i < 2);
}

int MainMenu_CountRoundTriggers(void *context)
{
    unsigned int total = 0;
    switch (Day_GetNearestRound()) {
    case 1:
        AddPair(context, g_Round1Triggers, &total);
        break;
    case 2:
        AddPair(context, g_Round2Triggers, &total);
        break;
    case 3:
        AddPair(context, g_Round3Triggers, &total);
        break;
    case 4:
        AddPair(context, g_Round4Triggers, &total);
        break;
    case 5:
        AddPair(context, g_Round5Triggers, &total);
        break;
    case 6:
        AddPair(context, g_Round6Triggers, &total);
        break;
    case 7:
        AddPair(context, g_Round7Triggers, &total);
        break;
    }
    return (int)total;
}
}
