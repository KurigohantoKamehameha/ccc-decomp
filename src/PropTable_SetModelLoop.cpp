extern "C" int PropTable_Get();
extern "C" int FieldModel_SetLoop(int, int);

extern "C" void PropTable_SetModelLoop(int p0, int p1, int arg2, int arg3)
{
    int r0 = PropTable_Get();
    if (r0 == 0) {
        return;
    }
    FieldModel_SetLoop(r0, p1);
    return;
}
