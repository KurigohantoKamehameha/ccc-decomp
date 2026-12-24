extern "C" int Inventory_GetFreeSpace();

extern "C" int Shop_IsStockFull(int arg0, int arg1)
{
    int result = Inventory_GetFreeSpace();
    if (result > 0) {
        return 0;
    }
    return 1;
}
