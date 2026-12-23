typedef struct Rotation {
    char pad[0xD4];
    float angle;
    float step;
} Rotation;

void Particle_UpdateSpin(Rotation *rotation)
{
    rotation->angle += rotation->step;
    if (rotation->angle < -360.0f) rotation->angle += 360.0f;
    if (!(rotation->angle <= 360.0f)) rotation->angle -= 360.0f;
}
