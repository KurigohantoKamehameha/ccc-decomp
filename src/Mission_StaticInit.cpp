extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK __record_needed_destruction(M2C_UNK *, M2C_UNK *);
extern M2C_UNK g_MissionGlobalDtorNode;
extern M2C_UNK g_MissionText;
void Mission_StaticInit(void)
{
  *((s32 *) (((s8 *) (&g_MissionText)) + 4)) = (*((s32 *) (((s8 *) (&g_MissionText)) + 0)) = 0);
  __record_needed_destruction(&g_MissionGlobalDtorNode, &g_MissionText);
}

}
