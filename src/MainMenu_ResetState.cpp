struct S1 { char pad0[0x36C]; int f36C; char pad370[0x8]; int f378; };
extern "C" void MainMenu_ResetState(S1 *p0)
{
    p0->f36C = 0;
    p0->f378 = -1;
}
