struct S1 {
    char pad0[0x390];
    int fields;
};

extern "C" int FieldMap_ReleasePak(int);

extern "C" void BattleEffectLoader_ReleaseField(S1 *p0)
{
    if (p0->fields == 0) {
        return;
    }
    FieldMap_ReleasePak(p0->fields);
}
