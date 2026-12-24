int Actor_GetRotation();
int LookAt_StartActorTarget();
int Actor_GetHeadPos();
void Actor_StartLookAtActor(unsigned int actor, unsigned int param_2, unsigned int mode)
{
  int new_var;
  unsigned int uVar1;
  unsigned char auStack_20[16];
  new_var = actor + 0x630;
  Actor_GetHeadPos(actor, auStack_20);
  uVar1 = Actor_GetRotation(actor);
  LookAt_StartActorTarget(new_var, mode, auStack_20, uVar1);
  return;
}
