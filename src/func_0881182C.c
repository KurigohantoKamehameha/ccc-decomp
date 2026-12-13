typedef struct {
    float x, y, z;
} Vec3;

extern double fabs(double);

void func_0881182C(Vec3 *output, const Vec3 *from, const Vec3 *to)
{
    float deltaX = from->x - to->x;
    float distanceX = (float)fabs(deltaX);
    float deltaY = from->y - to->y;
    float distanceY = (float)fabs(deltaY);
    float deltaZ = from->z - to->z;

    output->x = from->x;
    output->y = from->y;
    float distanceZ = (float)fabs(deltaZ);
    output->z = from->z;

    float tolerance = 0.1f;
    if (!(distanceX < tolerance))
        output->x = to->x;
    if (!(distanceY < tolerance))
        output->y = to->y;
    if (!(distanceZ < tolerance))
        output->z = to->z;
}
