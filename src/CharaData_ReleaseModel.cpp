extern "C" void Model_Unload(int);

extern "C" void CharaData_ReleaseModel(void *o, int a)
{
    Model_Unload(a);
}
