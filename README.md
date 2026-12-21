# CDHJetpackCppAndroid

A library-first Android sample with a portable C++20 math library in `core/`, a
single coarse-grained JNI entry point, and a Kotlin/Jetpack Compose host app in
`android/`. The math library has no Android or JNI dependencies and can be
built and tested independently.

## Run the core tests

On Linux or Termux (including ARM64), with CMake and a C++20 compiler installed:

```sh
cmake -S core -B build-core -DMATH_CORE_BUILD_TESTS=ON
cmake --build build-core
./build-core/math_core_tests
```

## Build the Android app

Open `android/` in Android Studio or use a compatible Gradle installation with
JDK 17, Android SDK 35, NDK 27.2.12479018, and CMake 3.22.1:

```sh
cd android
gradle assembleDebug
```

The debug APK is written to
`android/app/build/outputs/apk/debug/app-debug.apk`.

## Extend the math library

Add a C++20 math module under `core/` and expose its operation through
`math_core::execute` using a new `OpId`. The Android app can select that
operation by passing its ID and input array to the existing JNI entry point;
additional JNI functions are not needed.
