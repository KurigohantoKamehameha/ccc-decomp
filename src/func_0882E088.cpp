extern "C" int func_088F2C24(int, int);
extern "C" int func_088F2C64(int, int);
extern "C" int Camera_GetProjection(int);
extern "C" int Camera_GetView(int);
extern "C" int func_0882E088(int p0){ func_088F2C24((p0 + 80), (p0 + 832)); func_088F2C64((p0 + 80), (p0 + 816)); Camera_GetProjection((p0 + 80)); int r3 = Camera_GetView((p0 + 80)); return r3; }
