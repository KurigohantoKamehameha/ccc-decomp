struct S {
    char pad[0x15];
    char v[4];
};

extern "C" void *BattleCmd_FromSkillSlot(S *s)
{
    return s->v;
}
