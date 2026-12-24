extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK __record_needed_destruction(M2C_UNK *, M2C_UNK *);
extern M2C_UNK g_InfoMatPopGlobalDtorNode;
extern M2C_UNK g_InfoMatPopText;
void InfoMatPop_StaticInit(void)
{
  M2C_UNK *new_var;
  new_var = &g_InfoMatPopText;
  *((s32 *) (((s8 *) (&g_InfoMatPopText)) + 0)) = 0;
  *((s32 *) (((s8 *) new_var) + 4)) = 0;
  __record_needed_destruction(&g_InfoMatPopGlobalDtorNode, &g_InfoMatPopText);
}

}
