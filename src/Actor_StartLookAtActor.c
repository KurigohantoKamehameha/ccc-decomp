typedef unsigned char undefined1;
typedef unsigned int undefined4;
int Actor_GetRotation();
int LookAt_StartActorTarget();
int Actor_GetHeadPos();
void Actor_StartLookAtActor(unsigned int param_1, undefined4 param_2, undefined4 param_3)
{
  int new_var;
  undefined4 uVar1;
  undefined1 auStack_20[16];
  new_var = param_1 + 0x630;
  Actor_GetHeadPos(param_1, auStack_20);
  uVar1 = Actor_GetRotation(param_1);
  LookAt_StartActorTarget(new_var, param_3, auStack_20, uVar1);
  return;
}
