#include <jni.h>

#include "math_core/dispatcher.hpp"

#include <exception>
#include <span>
#include <string>
#include <vector>

extern "C" JNIEXPORT jstring JNICALL
Java_com_cdh_jetpackcpp_NativeBridge_execute(
    JNIEnv* env,
    jobject,
    jint op_id,
    jdoubleArray input_array) {
    if (input_array == nullptr) {
        return env->NewStringUTF("Error: inputs must not be null");
    }

    const jsize length = env->GetArrayLength(input_array);
    jdouble* elements = env->GetDoubleArrayElements(input_array, nullptr);
    if (elements == nullptr && length > 0) {
        return env->NewStringUTF("Error: unable to read inputs");
    }

    std::string result;
    try {
        const std::span<const double> inputs = elements == nullptr
            ? std::span<const double>{}
            : std::span<const double>{elements, static_cast<std::size_t>(length)};
        result = math_core::execute(static_cast<math_core::OpId>(op_id), inputs);
    } catch (const std::exception& error) {
        if (elements != nullptr) {
            env->ReleaseDoubleArrayElements(input_array, elements, JNI_ABORT);
        }
        return env->NewStringUTF((std::string("Error: ") + error.what()).c_str());
    }

    if (elements != nullptr) {
        env->ReleaseDoubleArrayElements(input_array, elements, JNI_ABORT);
    }
    return env->NewStringUTF(result.c_str());
}
