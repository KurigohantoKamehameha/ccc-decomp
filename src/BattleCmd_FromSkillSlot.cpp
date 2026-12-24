struct S {
    char pad[0x15];
    char v[4];
};

extern "C" void *BattleCmd_FromSkillSlot(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
