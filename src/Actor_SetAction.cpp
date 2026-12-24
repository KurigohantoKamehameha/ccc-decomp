extern "C" {

int Chara_GetMp(void *);
int Chara_SetMp(void *, int);
extern int D_FFF7FFF7;
void Actor_SetAction(void *actor, int arg1, int arg2)
{
  int new_var;
  int *temp_a3;
  int temp_a1;
  *((int *) (((signed char *) actor) + 0x34)) = arg1;
  temp_a1 = *((int *) (((signed char *) actor) + 0x1C));
  temp_a1 = temp_a1 | 2;
  *((int *) (((signed char *) actor) + 0x1C)) = temp_a1;
  new_var = temp_a1 & ((int) (&D_FFF7FFF7));
  temp_a3 = *((int **) (((signed char *) actor) + 0x8DC));
  *((int *) (((signed char *) actor) + 0x1C)) = (int) new_var;
  *temp_a3 = (*temp_a3) & (~1);
  if (((arg2 != 0) && ((*((int *) (((signed char *) actor) + 0x3C))) & 0x480)) && (Chara_GetMp(actor) <= 0))
  {
    Chara_SetMp(actor, 1);
  }
}

}
