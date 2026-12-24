extern "C" {

extern int Area_GetFloor(int);

extern int Area_GetStartFloor(int a)
{
    int new_var;
    new_var = a;
    if (new_var == 0x5A) {
        return 1;
    }
    return Area_GetFloor(a);
}
}
