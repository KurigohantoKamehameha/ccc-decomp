struct BgField;
extern "C" char D_22C300B[];
extern "C" int FieldEffect_FindById(void *);
extern "C" int FieldEffect_Spawn(void *);

extern "C" void BgField_SpawnGroundEffect(BgField *bgField)
{
    int r0 = FieldEffect_FindById((&D_22C300B));
    if (r0 != 0) {
        return;
    }
    FieldEffect_Spawn((&D_22C300B));
    return;
}
