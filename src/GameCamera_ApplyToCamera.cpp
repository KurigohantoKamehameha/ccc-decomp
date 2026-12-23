extern "C" int Camera_SetEye(int, int);
extern "C" int Camera_SetTarget(int, int);
extern "C" int Camera_GetProjection(int);
extern "C" int Camera_GetView(int);
extern "C" int GameCamera_ApplyToCamera(int p0){ Camera_SetEye((p0 + 80), (p0 + 832)); Camera_SetTarget((p0 + 80), (p0 + 816)); Camera_GetProjection((p0 + 80)); int r3 = Camera_GetView((p0 + 80)); return r3; }
