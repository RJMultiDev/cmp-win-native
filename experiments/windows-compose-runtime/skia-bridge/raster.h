#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CmpWinRaster CmpWinRaster;

__declspec(dllexport) uint32_t cmp_win_skia_abi_version(void);

// The caller owns the BGRA pixel buffer and keeps it alive until destroy.
// Colors use unpremultiplied 0xAARRGGBB, pixels use premultiplied BGRA.
__declspec(dllexport) CmpWinRaster* cmp_win_raster_wrap_bgra(
    void* pixels, uint64_t size, int32_t width, int32_t height, uint64_t row_bytes);
__declspec(dllexport) void cmp_win_raster_destroy(CmpWinRaster* raster);
__declspec(dllexport) void cmp_win_raster_clear(CmpWinRaster* raster, uint32_t argb);
__declspec(dllexport) void cmp_win_raster_rect(
    CmpWinRaster* raster, float left, float top, float right, float bottom, uint32_t argb);

#ifdef __cplusplus
}
#endif
