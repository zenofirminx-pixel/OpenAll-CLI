plugins{id("com.android.application");id("org.jetbrains.kotlin.android");id("org.jetbrains.kotlin.plugin.compose")}
android {
    namespace = "com.xemulateur.app"
    compileSdk = 35

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_17
        targetCompatibility = JavaVersion.VERSION_17
    }

    kotlinOptions {
        jvmTarget = "17"
    }
    ndkVersion = "27.2.12479018"
    defaultConfig {
        applicationId = "com.xpsp.app"
        minSdk = 26
        targetSdk = 35
        versionCode = 1
        versionName = "1.0.0"
        ndk { abiFilters += listOf("armeabi-v7a", "arm64-v8a", "x86_64") }
        externalNativeBuild { cmake { cppFlags("-std=c++17 -O3") } }
    }
    externalNativeBuild { cmake { path = file("src/main/cpp/CMakeLists.txt"); version = "3.22.1" } }
    buildFeatures { compose = true }
}
dependencies{implementation(platform("androidx.compose:compose-bom:2024.09.00"));implementation("androidx.compose.material3:material3");implementation("androidx.activity:activity-compose:1.9.2")}
