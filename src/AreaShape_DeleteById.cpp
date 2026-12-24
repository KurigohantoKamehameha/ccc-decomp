extern "C" int AreaShape_FindById();
extern "C" int AreaShape_DeleteWithObj(int);

extern "C" int AreaShape_DeleteById(void)
{
    int r0 = AreaShape_FindById();
    int r1 = AreaShape_DeleteWithObj(r0);
    return r1;
}
