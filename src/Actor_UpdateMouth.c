void Actor_UpdateHiShape(void *, int);
void Model_ReplaceTexture(void *, int, void *);
void Model_RestoreTexture(void *, int);
extern int s_eye;
extern int D_089A8264;
void Actor_UpdateMouth(void *actor)
{
  int temp_a0;
  int temp_s3;
  int var_a0;
  void *temp_s2;
  temp_s3 = *((int *) (((signed char *) actor) + 0x9B4));
  temp_s2 = (void *) (((signed char *) actor) + 0x3F0);
  if ((temp_s3 >= 0) && (temp_s3 < (*((int *) (((signed char *) actor) + 0x9A8)))))
  {
    Model_ReplaceTexture(temp_s2, (int) (&s_eye), (*((int *) (((signed char *) actor) + 0x9AC))) + (temp_s3 * 0x18));
    var_a0 = 1;
    if (temp_s3 != 0)
    {
      var_a0 = 0;
    }
    Actor_UpdateHiShape(actor, var_a0);
  }
  temp_a0 = *((int *) (((signed char *) actor) + 0x9D4));
  if ((temp_a0 >= 0) && (temp_a0 < (*((int *) (((signed char *) actor) + 0x9C8)))))
  {
 do { Model_ReplaceTexture(temp_s2, (int) (&D_089A8264), (*((int *) (((signed char *) actor) + 0x9CC))) + (temp_a0 * 0x18)); } while (0);
    return;
  }
  Model_RestoreTexture(temp_s2, (int) (&D_089A8264));
}
