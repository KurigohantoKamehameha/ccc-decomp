extern "C" void FieldEffect_Spawn(int);

extern "C" void Area_SpawnEffect(int a)
{
    switch (a) {
    case 2:
        FieldEffect_Spawn(0x22C2000);
        break;
    case 10:
        FieldEffect_Spawn(0x22C2014);
        break;
    }
}
