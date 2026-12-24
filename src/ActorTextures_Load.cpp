extern "C" int ActorTextures_Release(int);
extern "C" int TexPack_Load(int, int, int);
extern "C" int ActorTextures_Load(int set, int name)
{
    if (name == 0) {
        return 0;
    }
    ActorTextures_Release(set);
    TexPack_Load(name, set, 0);
    return 1;
}
