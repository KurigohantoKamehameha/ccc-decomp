extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
M2C_UNK memcpy(void *, M2C_UNK *, M2C_UNK *);
extern unsigned char D_08AF5E18;
extern M2C_UNK D_08B2984C;
extern M2C_UNK D_339D8;
void func_08807430(void)
{
  memcpy(0x5C + (&D_08AF5E18), &D_08B2984C, &D_339D8);
}

}
