extern "C" {

typedef struct Panel { char pad0[0xB4]; int fB4; } Panel;
int Select_GetCurrentArea(Panel *p);
int Select_GetAreaId(Panel *p, int id);
int Select_GetItemColor(Panel *p, int id)
{
    if (Select_GetCurrentArea(p) == id || Select_GetAreaId(p, id) < 0)
        return 0xFF808080;
    if (p->fB4 == id)
        return 0xFF48300D;
    return -1;
}

}
