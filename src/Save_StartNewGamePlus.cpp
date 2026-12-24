struct Save {
    long long stamp;
    int playerId;
    char pad0C[0x18];
    int servantId;
    char pad28[4];
    int clearCount;
    char pad30[0x10];
    char config[0x1C];
    char pad5C[0xC];
    int chapter;
    char pad6C[4];
    int money;
    char pad74[0x14];
    char names[3][12];
    int playerProfile;
    char padB0[0x14];
    char items[0xC00];
    char pad[0x20];
    char enemyKills[0x1B8];
};

extern "C" {
void *memset(void *, int, unsigned);
void *memcpy(void *, const void *, unsigned);
char *strcpy(char *, const char *);
extern Save g_Save;
extern int D_08AF5E1C;
extern int g_Flags[256], g_Vars[256];
extern const int g_NewGamePlusFlags[258];
int Flag_Get(int);
int Var_Get(int);
void Inventory_CarryOver(void *, const void *);
void Inventory_SetCount(int, int, int);
void Save_SetPlayer(int);

void Save_StartNewGamePlus(void)
{
    char block[0x1B8];
    char items[0xC00];
    char head[0x1C];
    int flags[256];
    int vars[256];
    char names[3][12];
    int pairs[2];
    int flagIds[258];
    int varIds[4];
    int i;
    memset(flags, 0, 0x400);
    memset(vars, 0, 0x400);
    long long stamp = g_Save.stamp;
    int f70 = g_Save.money;
    int f2C = g_Save.clearCount;
    memcpy(head, g_Save.config, 0x1C);
    memcpy(block, g_Save.enemyKills, 0x1B8);
    memcpy(items, g_Save.items, 0xC00);
    memcpy(flagIds, g_NewGamePlusFlags, 0x408);
    for (i = 0; i < 258; i++) {
        if (Flag_Get(flagIds[i])) {
            int k = flagIds[i];
            int w = k / 32;
            int bit = k % 32;
            flags[w] |= 1 << bit;
        }
    }
    varIds[0] = 0x5B;
    varIds[1] = 0x5C;
    varIds[2] = 0x5D;
    varIds[3] = 0x5E;
    for (i = 0; i < 4; i++)
        vars[varIds[i]] = Var_Get(varIds[i]);
    strcpy(names[0], g_Save.names[0]);
    strcpy(names[1], g_Save.names[1]);
    strcpy(names[2], g_Save.names[2]);
    int fAC = g_Save.playerProfile;
    memset(&g_Save, 0, 0x67410);
    g_Save.money = f70;
    g_Save.clearCount = f2C;
    g_Save.stamp = stamp;
    memcpy(g_Save.config, head, 0x1C);
    memcpy(g_Save.enemyKills, block, 0x1B8);
    memcpy(g_Flags, flags, 0x400);
    memcpy(g_Vars, vars, 0x400);
    strcpy(g_Save.names[0], names[0]);
    strcpy(g_Save.names[1], names[1]);
    strcpy(g_Save.names[2], names[2]);
    g_Save.playerProfile = fAC;
    Inventory_CarryOver(g_Save.items, items);
    pairs[0] = 0x650002;
    pairs[1] = 0x660000;
    for (i = 0; i < 2; i++)
        Inventory_SetCount(pairs[i] >> 16, pairs[i] & 0xFFFF, 0);
    Save_SetPlayer(-1);
    g_Save.playerId = -1;
    g_Save.servantId = -1;
    g_Save.chapter = 3;
}
}
