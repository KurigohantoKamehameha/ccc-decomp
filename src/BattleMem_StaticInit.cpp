extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK __record_needed_destruction(M2C_UNK *, M2C_UNK *);
extern M2C_UNK g_BattleGlobalsDtorNode;
extern M2C_UNK g_BattleMem;
void BattleMem_StaticInit(void)
{
  *((s32 *) (((s8 *) (&g_BattleMem)) + 0xC)) = (*((s32 *) (((s8 *) (&g_BattleMem)) + 8)) = (*((s32 *) (((s8 *) (&g_BattleMem)) + 4)) = (*((s32 *) (((s8 *) (&g_BattleMem)) + 0)) = 0)));
  __record_needed_destruction(&g_BattleGlobalsDtorNode, &g_BattleMem);
}

}
