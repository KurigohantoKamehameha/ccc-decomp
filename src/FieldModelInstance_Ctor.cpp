extern "C" void Model_Ctor(void *, int, int, int);

extern "C" void *FieldModelInstance_Ctor(void *p, int b, int c, int d)
{
    Model_Ctor(p, b, c, d);
    return p;
}
