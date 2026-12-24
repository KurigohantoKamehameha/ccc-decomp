#include "game/game_camera.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;

undefined4 GameCamera_IsShaking(GameCamera *param_1)

{
  if (((param_1->shakeFrames < param_1->shakeFrame) &&
      (param_1->shakeForever == '\0')) ||
     ((param_1->shakeFrame == -1 && (param_1->shakeForever == '\0')))) {
    return 0;
  }
  return 1;
}
