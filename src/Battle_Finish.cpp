extern "C" int Battle_DecideResult();
extern "C" int Battle_RunSubScript(int, int);

extern "C" void Battle_Finish(int p0)
{
    Battle_DecideResult();
    Battle_RunSubScript(p0, 6);
}
