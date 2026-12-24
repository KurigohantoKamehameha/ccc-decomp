struct S1 { char pad0[0x390]; int f390; };
extern "C" int FieldMap_RequestPak(int, int, int);
extern "C" void BattleEffectLoader_RequestField(S1 *p0, int map)
{
    if (p0->f390 == 0) {
        return;
    }
    FieldMap_RequestPak(p0->f390, map, map);
}
