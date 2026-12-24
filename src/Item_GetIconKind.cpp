struct Item { int kind, id; char p[0x4C]; int f54, f58; bool Is(int k) { return f54 == 3 && f58 == k; } };
inline int Rank(Item *it) { if (it->f54 == 3 && it->f58 == 0) return 3; int r = 1; if (it->f54 == 3 && it->f58 == 1) r = 4; return r; }
extern "C" {
Item *Item_Find(int, int);
void *Equip_Find(int, int);
int Item_GetIconKind(int kind, int id)
{
    Item *it = Item_Find(kind, id);
    void *eq = Equip_Find(kind, id);
    if (it) {
        switch (it->kind << 16 | it->id) {
        case 0x150000:
        case 0x150001:
        case 0x150002:
        case 0x150003:
        case 0x150004:
        case 0x150005:
        case 0x160000:
        case 0x160001:
        case 0x160002:
        case 0x160003:
        case 0x160004:
        case 0x160005:
        case 0x170000:
        case 0x170001:
        case 0x170002:
        case 0x170003:
        case 0x170004:
        case 0x170005:
        case 0x180000:
        case 0x180001:
        case 0x180002:
        case 0x180003:
        case 0x180004:
        case 0x180005:
        case 0x190000:
        case 0x190001:
        case 0x190002:
        case 0x190003:
        case 0x190004:
        case 0x190005:
        case 0x1A0000:
        case 0x1A0001:
        case 0x1A0002:
        case 0x1A0003:
        case 0x1A0004:
        case 0x1A0005:
            return 4;
        case 0x1C0000:
        case 0x1C0001:
        case 0x1D0000:
        case 0x1D0001:
        case 0x1D0002:
        case 0x1D0003:
        case 0x1D0004:
        case 0x1E0000:
        case 0x1E0001:
        case 0x1E0002:
        case 0x1E0003:
        case 0x1E0004:
            return 5;
        }
        return Rank(it);
    }
    if (eq)
        return 2;
    return 0;
}
}
