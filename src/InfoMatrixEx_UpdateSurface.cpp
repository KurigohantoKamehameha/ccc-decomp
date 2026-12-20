extern "C" int InfoMatrixEx_GetResourceId();
extern "C" int Surface_SetResource(int, int);
extern "C" int InfoMatrixEx_UpdateSurface(int p0){ int r0 = InfoMatrixEx_GetResourceId(); int r1 = Surface_SetResource((p0 + 4304), r0); return r1; }
