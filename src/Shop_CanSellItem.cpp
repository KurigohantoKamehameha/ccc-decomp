#include "game/shop.h"

extern "C" int Shop_CanSellItem(Shop* p0){ if (p0 == 0) { return 0; } return (0 < p0->indicator.packId); }
