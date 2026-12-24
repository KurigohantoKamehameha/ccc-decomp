#include "game/popup_dialog.h"

extern "C" int PopupDialog_IsOpen(PopupDialog* p0){  return (p0->state != 0); }
