typedef struct O { char p[0x2A4]; int mode; } O;
extern void SaveMenu_UpdateMain(O *);
extern void SaveMenu_UpdateTwoEntryMain(O *);
extern void SaveMenu_UpdateAutoSave(O *);
void SaveMenu_Update(O *o)
{
    int m = o->mode;
    if (m == 1) SaveMenu_UpdateMain(o);
    else if (m == 0) SaveMenu_UpdateTwoEntryMain(o);
    else if (m == 2) SaveMenu_UpdateAutoSave(o);
}
