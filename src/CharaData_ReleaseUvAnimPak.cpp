struct CharacterData;
extern "C" void UvAnimPak_Release(int);

extern "C" void CharaData_ReleaseUvAnimPak(CharacterData *characterData, int a)
{
    UvAnimPak_Release(a);
}
