extern "C" int AreaShape_FindById();
extern "C" int AreaShape_DeleteWithObj(int);

extern "C" void AreaShape_DeleteById(int arg0)
{
    int r0 = AreaShape_FindById();
    AreaShape_DeleteWithObj(r0);
}
