#include "raster.h"

#include <new>
#include <utility>

#include "include/core/SkCanvas.h"
#include "include/core/SkImageInfo.h"
#include "include/core/SkPaint.h"
#include "include/core/SkRect.h"
#include "include/core/SkSurface.h"

struct CmpWinRaster {
    sk_sp<SkSurface> surface;
};

uint32_t cmp_win_skia_abi_version() {
    return 1;
}

CmpWinRaster* cmp_win_raster_wrap_bgra(
    void* pixels, uint64_t size, int32_t width, int32_t height, uint64_t row_bytes
) {
    if (!pixels || width <= 0 || height <= 0 ||
        row_bytes < uint64_t(width) * 4 || row_bytes % 4 != 0 ||
        row_bytes > size / uint64_t(height)) {
        return nullptr;
    }
    const auto info = SkImageInfo::Make(width, height, kBGRA_8888_SkColorType, kPremul_SkAlphaType);
    auto surface = SkSurfaces::WrapPixels(info, pixels, row_bytes);
    return surface ? new (std::nothrow) CmpWinRaster{std::move(surface)} : nullptr;
}

void cmp_win_raster_destroy(CmpWinRaster* raster) {
    delete raster;
}

void cmp_win_raster_clear(CmpWinRaster* raster, uint32_t argb) {
    raster->surface->getCanvas()->clear(argb);
}

void cmp_win_raster_rect(
    CmpWinRaster* raster, float left, float top, float right, float bottom, uint32_t argb
) {
    SkPaint paint;
    paint.setColor(argb);
    raster->surface->getCanvas()->drawRect(SkRect::MakeLTRB(left, top, right, bottom), paint);
}
