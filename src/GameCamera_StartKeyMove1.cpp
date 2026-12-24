extern "C" int GameCamera_StartKeyMove(int, int);

extern "C" int GameCamera_StartKeyMove1(int p0)
{
    int result = GameCamera_StartKeyMove(p0, 1);
    return result;
}
