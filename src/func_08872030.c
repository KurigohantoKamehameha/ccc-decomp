typedef unsigned char uchar;
extern int g_Bpt;
int Task_IsEnabled();
uchar func_08872030(void)
{
  uchar uVar1;
  if ((g_Bpt == ((void *) 0x0)) || ((*((int *) (((int) g_Bpt) + 0x48))) == 2))
  {
    return '\0';
    return uVar1;
  }
  uVar1 = Task_IsEnabled(g_Bpt);
}
