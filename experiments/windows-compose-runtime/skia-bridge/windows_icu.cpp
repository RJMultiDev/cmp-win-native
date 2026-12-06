#include "SkLoadICU.h"

extern "C" __declspec(dllexport) int cmp_win_skiko_load_icu() {
    return SkLoadICU() ? 1 : 0;
}
