extern "C" int Actor_DrawBlobShadow(int, int, float);
extern "C" void BattleUnit_DrawShadow(int p0)
{
    if (p0 == 0) {
        return;
    }
    Actor_DrawBlobShadow(p0, 1, 0.0f);
}
