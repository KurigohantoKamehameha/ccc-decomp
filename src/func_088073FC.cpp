extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
M2C_UNK memcpy(M2C_UNK *, void *, M2C_UNK *);
extern char D_08AF5E18;
extern M2C_UNK D_08B2984C;
extern M2C_UNK D_339D8;
void func_088073FC(void)
{
  memcpy(&D_08B2984C, (&D_08AF5E18) + 0x5C, &D_339D8);
}

}
