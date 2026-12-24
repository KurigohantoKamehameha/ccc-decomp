extern "C" int GameCamera_StartKeyMove(int, int);

extern "C" void GameCamera_StartKeyMove1(int p0, int arg1)
{
    GameCamera_StartKeyMove(p0, 1);
}
