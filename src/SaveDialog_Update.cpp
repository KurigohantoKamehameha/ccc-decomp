extern "C" int sceUtilitySavedataUpdate(int);

extern "C" int SaveDialog_Update(void)
{
    return sceUtilitySavedataUpdate(2);
}
