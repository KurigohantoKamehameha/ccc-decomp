#include "game/funcs.h"
#include "game/protos.h"
#include "game/info_matrix.h"
struct S2;
struct S3;

struct S2 { int f0[1]; };
struct S3 { int f0[1]; };
extern "C" S2 g_InfoMatrixTabImages;
extern "C" int g_InfoMatrixMtxTab00Part;
extern "C" S3 g_InfoMatrixCategoryImages;
extern "C" int g_InfoMatrixMtxCgr00Part;
extern "C" void InfoMatrix_SetTabImages(InfoMatrix* p0){ if (!(p0->f1304 < 0)) { if (!((p0->f1304 < 4) == 0)) { Layout_SetPartNamed(((char*)p0 + 176), g_InfoMatrixMtxTab00Part, g_InfoMatrixTabImages.f0[p0->f1304]); Layout_SetPartNamed(((char*)p0 + 176), g_InfoMatrixMtxCgr00Part, g_InfoMatrixCategoryImages.f0[p0->f1304]); } } return; }
