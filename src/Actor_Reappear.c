void Actor_SpawnReappearEffect(int param_1);
void Actor_StartFade(int param_1,unsigned int param_2,unsigned int param_3,unsigned int param_4);

void Actor_Reappear(int param_1)
{
  *(unsigned int *)(param_1 + 0xdc) = 0x5a;
  Actor_StartFade(param_1,1,0xffffffff,4);
  *(unsigned int *)(param_1 + 0x40) = *(unsigned int *)(param_1 + 0x40) & 0xfffeffff;
  Actor_SpawnReappearEffect(param_1);
  if ((*(int *)(param_1 + 0x934) != 0) &&
     ((*(unsigned int *)(*(int *)(param_1 + 0x934) + 0x40) & 0x30000) != 0)) {
    Actor_StartFade(param_1,1,0xffffffff,4);
    *(unsigned int *)(param_1 + 0x40) = *(unsigned int *)(param_1 + 0x40) & 0xfffeffff;
    Actor_SpawnReappearEffect(*(unsigned int *)(param_1 + 0x934));
  }
  return;
}
