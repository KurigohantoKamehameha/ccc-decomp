struct BgField;
extern "C" char D_22C300B[];
extern "C" int FieldEffect_FindById(void *);
extern "C" int Effect_RequestEnd(int);

extern "C" void BgField_DeleteGroundEffect(BgField *bgField)
{
    int r0 = FieldEffect_FindById((&D_22C300B));
    if (r0 == 0) {
        return;
    }
    Effect_RequestEnd(r0);
    return;
}
