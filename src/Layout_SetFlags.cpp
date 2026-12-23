extern "C" {

typedef int s32;
typedef signed char s8;
void Mob_SetPartFlags(void *, int);
extern s32 D_08A2933C;
void Layout_SetFlags(void *arg0, unsigned long arg1)
{
  *((s32 *) (((s8 *) arg0) + 4)) = (s32) ((*((s32 *) (((s8 *) arg0) + 4))) | arg1);
  if (arg1 & D_08A2933C)
  {
    Mob_SetPartFlags(*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0)))) + 4)), 0x200);
  }
}

}
