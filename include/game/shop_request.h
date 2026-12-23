#ifndef GAME_SHOP_REQUEST_H
#define GAME_SHOP_REQUEST_H

struct ShopRequestByte {
    unsigned char value;

    ShopRequestByte() {}
    ShopRequestByte(const ShopRequestByte &other) : value(other.value) {}
};

struct ShopRequest {
    int selling, f04, f08, f0C, f10, f14;
    int quantity, item, kind, f24;
    signed char list[48];
    unsigned char f58, f59, f5A, f5B;
    ShopRequestByte f5C;
};

struct ShopMenu {
    char pad00[0xCC4];
    ShopRequest request;
};

extern "C" void Shop_DrawConfirmText(ShopMenu *, int, int, int, int, int, const char *);

#endif
