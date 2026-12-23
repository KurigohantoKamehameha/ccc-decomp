typedef struct Col { unsigned char r, g, b, a; } Col;
typedef union UC { unsigned int i; Col c; } UC;
typedef struct O4 { char p[0x28]; unsigned int c0; unsigned int c1; } O4;
void ScrollBar_SetAlpha(O4 *o, unsigned char a)
{
    UC u;
    u.i = o->c0;
    u.c.a = a;
    o->c0 = u.i;
    u.i = o->c1;
    u.c.a = a;
    o->c1 = u.i;
}
