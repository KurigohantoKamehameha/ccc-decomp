extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK __record_needed_destruction(M2C_UNK *, M2C_UNK *);
extern M2C_UNK g_SgDirGlobalDtorNode;
extern M2C_UNK g_SgDirText;
void SgDir_StaticInit(void)
{
  M2C_UNK *new_var;
  new_var = &g_SgDirText;
  *((s32 *) (((s8 *) (&g_SgDirText)) + 0)) = 0;
  *((s32 *) (((s8 *) new_var) + 4)) = 0;
  new_var = &g_SgDirGlobalDtorNode;
  __record_needed_destruction(new_var, &g_SgDirText);
}

}
