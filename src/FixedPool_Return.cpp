#include "game/funcs.h"
#include "game/protos.h"
extern "C" void FixedPool_Return(char* a, char* b){ char* c = b - 12; DList_InsertAfter(a + 8, c); }
