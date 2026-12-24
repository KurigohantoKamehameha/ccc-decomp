#include "game/funcs.h"
#include "game/popup_dialog.h"
extern "C" int PopupDialog_Close(PopupDialog* p0){ int r0 = Layout_Release(((char*)p0 + 16)); p0->state = 0; return r0; }
