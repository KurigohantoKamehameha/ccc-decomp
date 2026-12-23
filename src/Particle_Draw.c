typedef struct X { char p[0xA8]; int kind; } X;
typedef struct O { char p[0x23D]; signed char flags; } O;
void Particle_DrawQuad(O *, X *, int);
void Particle_DrawPoint(O *, X *, int);
void Particle_DrawModel(O *, X *, int);
void Particle_DrawTrail(O *, X *, int);
void Particle_Draw(O *o, X *x, int a)
{
    if (o->flags & 8) {
        switch (x->kind) {
        case 0: Particle_DrawQuad(o, x, a); break;
        case 1: Particle_DrawPoint(o, x, a); break;
        case 2: Particle_DrawModel(o, x, a); break;
        case 5: Particle_DrawTrail(o, x, a); break;
        case 3: case 4: case 6: case 7: break;
        }
    }
    o->flags &= ~0x10;
}
