extern "C" unsigned char g_IsClearData;

extern "C" void SaveData_SetIsClearData(unsigned char x)
{
    g_IsClearData = x;
}
