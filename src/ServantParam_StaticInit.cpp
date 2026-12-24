extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
void *ServantParam_Ctor(void *);
extern unsigned char g_Save;
extern M2C_UNK D_08B28D4C;
extern M2C_UNK D_08B2A6A0;
extern M2C_UNK D_08B5C724;
void ServantParam_StaticInit(void)
{
  ServantParam_Ctor((&g_Save) + 0xEB0);
  ServantParam_Ctor(&D_08B28D4C);
  ServantParam_Ctor(&D_08B2A6A0);
  ServantParam_Ctor(&D_08B5C724);
}

}
