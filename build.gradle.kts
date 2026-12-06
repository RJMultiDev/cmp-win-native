plugins {
    alias(libs.plugins.kotlin.multiplatform) apply false
    alias(libs.plugins.kotlin.compose) apply false
    alias(libs.plugins.kotlin.serialization) apply false
    alias(libs.plugins.ksp) apply false
}

// Composite consumers use these coordinates for dependency substitution.
subprojects {
    group = "io.github.rjmultidev.windowscompose"
    version = "0.1.5"
}
