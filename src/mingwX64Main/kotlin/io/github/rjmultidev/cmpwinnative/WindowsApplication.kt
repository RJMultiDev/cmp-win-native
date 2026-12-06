package io.github.rjmultidev.cmpwinnative

import androidx.compose.runtime.Composable

/** Opens a Win32 window and runs the Compose event loop on the caller's thread. */
fun windowsApplication(
    title: String,
    width: Int = 1100,
    height: Int = 750,
    onCloseRequest: (() -> Boolean)? = null,
    content: @Composable () -> Unit,
) = studio.kherry.windows.win32ComposeApplication(title, width, height, onCloseRequest, content)
