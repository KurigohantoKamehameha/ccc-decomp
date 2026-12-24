extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK __record_needed_destruction(M2C_UNK *, M2C_UNK *);
extern M2C_UNK g_ShopGlobalDtorNode;
extern M2C_UNK g_ShopFiles;
void Shop_StaticInit(void)
{
  *((s32 *) (((s8 *) (&g_ShopFiles)) + 0x10)) = (*((s32 *) (((s8 *) (&g_ShopFiles)) + 0xC)) = (*((s32 *) (((s8 *) (&g_ShopFiles)) + 8)) = (*((s32 *) (((s8 *) (&g_ShopFiles)) + 4)) = (*((s32 *) (((s8 *) (&g_ShopFiles)) + 0)) = 0))));
  __record_needed_destruction(&g_ShopGlobalDtorNode, &g_ShopFiles);
}

}
