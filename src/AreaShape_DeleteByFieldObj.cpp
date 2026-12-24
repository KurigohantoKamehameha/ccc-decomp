extern "C" int AreaShape_FindByFieldObj();
extern "C" int AreaShape_Delete(int);

extern "C" int AreaShape_DeleteByFieldObj(void)
{
    int r0 = AreaShape_FindByFieldObj();
    int r1 = AreaShape_Delete(r0);
    return r1;
}
