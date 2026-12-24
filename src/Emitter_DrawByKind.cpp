struct Emitter;
extern "C" int Emitter_DrawKind4(int, int);
extern "C" int Emitter_DrawKind6(int, int);
extern "C" int Emitter_DrawFlares(int, int);
extern "C" int Emitter_DrawBlur(int, int);
extern "C" int Emitter_DrawKind9(int, int);

extern "C" void Emitter_DrawByKind(Emitter *emitter, int a)
{
    switch (*(int *)(((int)emitter) + 0xA8)) {
    case 4:
        Emitter_DrawKind4((int)emitter, a);
        break;
    case 6:
        Emitter_DrawKind6((int)emitter, a);
        break;
    case 7:
        Emitter_DrawFlares((int)emitter, a);
        break;
    case 8:
        Emitter_DrawBlur((int)emitter, a);
        break;
    case 9:
        Emitter_DrawKind9((int)emitter, a);
        break;
    }
}
