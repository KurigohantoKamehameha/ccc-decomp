extern "C" int GameOver_Create();
extern "C" int GameOver_Open();

extern "C" int GameOverState_Open(void)
{
    int r0 = GameOver_Create();
    if (r0 == 0) {
        return 0;
    }
    GameOver_Open();
    return 0x1;
}
