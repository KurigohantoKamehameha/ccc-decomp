extern "C" int Emitter_DrawScreenParticles(int, int);

extern "C" int Emitter_DrawKind9(int a, int b)
{
    return Emitter_DrawScreenParticles(a, b);
}
