struct S1 {
    char pad0[0x390];
    int fields;
};

extern "C" int FieldMap_RequestPak(int, int, int);

extern "C" void BattleEffectLoader_RequestField(void *p0Arg, int map, int arg2)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p0->fields == 0) {
        return;
    }
    FieldMap_RequestPak(p0->fields, map, map);
}
