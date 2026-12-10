extern "C" {

typedef struct Panel { char pad0[0xB4]; int fB4; } Panel;
int func_088CBBB0(Panel *p);
int func_088CBC14(Panel *p, int id);
int func_088CBED8(Panel *p, int id)
{
    if (func_088CBBB0(p) == id || func_088CBC14(p, id) < 0)
        return 0xFF808080;
    if (p->fB4 == id)
        return 0xFF48300D;
    return -1;
}

}
