float Angle_AbsDiff(float p0, float p1);

unsigned int LookTurn_IsInRange(float *param_1)
{
  float fVar1;

  fVar1 = Angle_AbsDiff(param_1[3],*param_1);
  if (60.0 < fVar1) {
    return 0;
  }
  return 1;
}
