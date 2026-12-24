struct EffectView;
extern "C" int Effect_FreeTracks(int, int, int, int);

extern "C" void Effect_ClearTracksOf(EffectView *effectView, int b, int c, int d)
{
    Effect_FreeTracks((int)effectView, b, c, d);
}
