extern "C" int Emitter_DrawKind4(int, int);
extern "C" int Emitter_DrawKind6(int, int);
extern "C" int Emitter_DrawFlares(int, int);
extern "C" int Emitter_DrawBlur(int, int);
extern "C" int Emitter_DrawKind9(int, int);

extern "C" void Emitter_DrawByKind(int o, int a)
{
    switch (*(int *)(o + 0xA8)) {
    case 4:
        Emitter_DrawKind4(o, a);
        break;
    case 6:
        Emitter_DrawKind6(o, a);
        break;
    case 7:
        Emitter_DrawFlares(o, a);
        break;
    case 8:
        Emitter_DrawBlur(o, a);
        break;
    case 9:
        Emitter_DrawKind9(o, a);
        break;
    }
}
