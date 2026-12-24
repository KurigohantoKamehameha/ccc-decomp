extern "C" int GameCamera_StartKeyMove(int, int);

extern "C" int GameCamera_StartKeyMove0(int p0)
{
    int result = GameCamera_StartKeyMove(p0, 0);
    return result;
}
