typedef struct { int type, index; char pad[0x54]; int price; } Item;
typedef struct { char pad[0x70]; int money; } Save;
extern Save g_Save;
extern int func_088BD034(int, int);
extern int func_08804978(int, int);
int func_088BCED4(Item *item, int count, int *remaining)
{
    if (item && !func_088BD034(item->type, item->index) && func_08804978(item->type, item->index) > 0) {
        int price = item->price * count;
        int money = g_Save.money;
        if (remaining)
            *remaining = money - price;
        if (money > 0)
            return money >= price;
    }
    return 0;
}
