#include "game/game_camera.h"

extern "C" int GameCamera_EvalMove(GameCamera *, int, int, Vec3WA *, Vec3WA *);

extern "C" void GameCamera_UpdateMove(GameCamera *view)
{
    Vec3WA temp, point, center;
    float xValue;
    temp.x = xValue = view->eye.x;
    temp.y = view->eye.y;
    temp.z = view->eye.z;
    GameCamera *viewValue = view;
    point = temp;
    temp.x = viewValue->target.x;
    GameCamera *view2 = view;
    temp.y = view2->target.y;
    temp.z = view2->target.z;
    center = temp;
    view->moveDone = GameCamera_EvalMove(view, view->moveEase, view->moveFrames, &point, &center);
    view2->eye = point;
    view2->target = center;
}
