package rj.compose.smoke

import platform.windows.HWND
import rj.compose.touchsmoke.cmp_win_inject_touch

internal fun injectSmokeTouch(window: HWND): Boolean {
    val result = cmp_win_inject_touch(window, 20, 20)
    check(result >= 0) { "Windows injected a touch press but could not release it" }
    return result == 1
}
