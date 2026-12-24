extern "C" int GameOver_UpdateClose();
extern "C" int GameOver_Destroy();

extern "C" int GameOverState_UpdateClose(void)
{
    int r0 = GameOver_UpdateClose();
    if (r0 == 0) {
        return 0;
    }
    GameOver_Destroy();
    return 0x1;
}
