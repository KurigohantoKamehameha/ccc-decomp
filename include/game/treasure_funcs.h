#ifndef GAME_TREASURE_FUNCS_H
#define GAME_TREASURE_FUNCS_H

typedef struct Script Script;
typedef struct TreasureEntry TreasureEntry;

#ifdef __cplusplus
extern "C" {
#endif
int Treasure_GetMessageKind(int a, int b, int c);
TreasureEntry *Treasure_GetTable(void);
unsigned int Treasure_GiveItem(unsigned int param_1, unsigned int param_2, unsigned int param_3);
void Treasure_Init(void);
int Treasure_Load(int p0);
int Treasure_Open(int unused, int a1);
int Treasure_OpenByGroup(Script *script, int p1);
void Treasure_Release(void);
void Treasure_SetTextVars(int p0, int p1, int p2);
#ifdef __cplusplus
}
#endif

#endif
