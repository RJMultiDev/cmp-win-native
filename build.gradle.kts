plugins {
    alias(libs.plugins.kotlin.multiplatform)
    alias(libs.plugins.kotlin.compose)
    alias(libs.plugins.kotlin.serialization) apply false
    alias(libs.plugins.ksp) apply false
}

group = "rj"
version = "0.1.5"

kotlin {
    mingwX64()
    sourceSets.commonMain.dependencies {
        api(project(":windowsComposeMaterial3"))
    }
}

// Keep the individual modules available to existing consumers.
subprojects {
    group = "rj.windowscompose"
    version = "0.1.5"
}
