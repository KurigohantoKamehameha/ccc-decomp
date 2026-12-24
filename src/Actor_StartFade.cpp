struct S1 { char pad0[0xE8]; int fadeState; int fadeFrom; int fadeTo; int fadeCur; int fadeTime; int fadeLength; };
extern "C" void Actor_StartFade(S1 *p0, int p1, int p2, int p3)
{
    p0->fadeState = p1;
    p0->fadeFrom = p0->fadeCur;
    p0->fadeTo = p2;
    p0->fadeLength = p3;
    p0->fadeTime = 0;
}
