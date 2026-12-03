extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void func_08825AE0(void *, int);
M2C_UNK memcpy(M2C_UNK *, void *, M2C_UNK);
extern char D_08AF5E18;
extern M2C_UNK D_08B28D34;
extern M2C_UNK D_08B28D4C;
extern M2C_UNK D_08B28DB8;
extern M2C_UNK D_08B28DCC;
void func_088068B4(void)
{
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0xE9C)) = 0;
  memcpy(&D_08B28D34, (&D_08AF5E18) + 0xCC4, 0x16);
  memcpy(&D_08B28D4C, (&D_08AF5E18) + 0xEB0, 0x6C);
  memcpy(&D_08B28DB8, (&D_08AF5E18) + 0xB0, 0x14);
  if (1)
  {
    func_08825AE0(&D_08B28DCC, 0);
  }
}

}
