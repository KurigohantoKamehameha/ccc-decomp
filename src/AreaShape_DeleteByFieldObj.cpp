extern "C" int AreaShape_FindByFieldObj();
extern "C" int AreaShape_Delete(int);

extern "C" void AreaShape_DeleteByFieldObj(int arg0)
{
    int r0 = AreaShape_FindByFieldObj();
    AreaShape_Delete(r0);
}
