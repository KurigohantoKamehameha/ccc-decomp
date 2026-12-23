extern "C" int Inventory_GetFreeSpace();
extern "C" int Shop_IsStockFull(void){ int r0 = Inventory_GetFreeSpace(); if (r0 > 0) { return 0; } return 0x1; }
