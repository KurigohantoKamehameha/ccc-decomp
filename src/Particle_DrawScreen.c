typedef struct X { char p[0xA8]; int kind; } X;
typedef struct O O;
void Particle_DrawBurst(O *, X *, int);
void Particle_DrawKind6(O *, X *, int);
void Particle_DrawBlur(O *, X *, int);
void Particle_DrawKind9(O *, X *, int);
void Particle_DrawScreen(O *o, X *x, int a)
{
    switch (x->kind) {
    case 4: Particle_DrawBurst(o, x, a); break;
    case 6: Particle_DrawKind6(o, x, a); break;
    case 8: Particle_DrawBlur(o, x, a); break;
    case 9: Particle_DrawKind9(o, x, a); break;
    }
}
