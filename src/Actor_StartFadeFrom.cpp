struct S1 { char pad0[0xE8]; int fadeState; int fadeFrom; int fadeTo; char padF4[0x4]; int fadeTime; int fadeLength; };
extern "C" void Actor_StartFadeFrom(S1 *p0, int p1, int p2, int p3, int p4)
{
    p0->fadeState = p1;
    p0->fadeFrom = p2;
    p0->fadeTo = p3;
    p0->fadeLength = p4;
    p0->fadeTime = 0;
}
