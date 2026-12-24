struct CharacterData;
extern "C" void Model_Unload(int);

extern "C" void CharaData_ReleaseModel(CharacterData *characterData, int a)
{
    Model_Unload(a);
}
