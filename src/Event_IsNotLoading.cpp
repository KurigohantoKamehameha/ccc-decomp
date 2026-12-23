#include "game/event.h"

extern "C" int Event_IsNotLoading(Event* p0){  return ((p0->busy ^ 0x2) != 0); }
