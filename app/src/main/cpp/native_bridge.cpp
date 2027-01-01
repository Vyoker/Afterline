#include <jni.h>
#include <cstdint>
#include <string>
#include "engine/Engine.h"

namespace { afterline::Engine engine; }

extern "C" JNIEXPORT void JNICALL
Java_com_afterline_game_NativeBridge_nativeInit(JNIEnv*, jobject, jint width, jint height) {
    engine.initialize(width, height);
}
extern "C" JNIEXPORT void JNICALL
Java_com_afterline_game_NativeBridge_nativeSetAtlas(JNIEnv* env, jobject, jintArray pixels,
                                                    jint width, jint height) {
    if (pixels == nullptr || width <= 0 || height <= 0) return;
    jint* data = env->GetIntArrayElements(pixels, nullptr);
    if (data == nullptr) return;
    engine.setAtlas(reinterpret_cast<const uint32_t*>(data), width, height);
    env->ReleaseIntArrayElements(pixels, data, JNI_ABORT);
}
extern "C" JNIEXPORT void JNICALL
Java_com_afterline_game_NativeBridge_nativeResize(JNIEnv*, jobject, jint width, jint height) {
    engine.resize(width, height);
}
extern "C" JNIEXPORT void JNICALL
Java_com_afterline_game_NativeBridge_nativeRender(JNIEnv*, jobject, jfloat deltaSeconds) {
    engine.update(deltaSeconds);
    engine.render();
}
extern "C" JNIEXPORT void JNICALL
Java_com_afterline_game_NativeBridge_nativeShutdown(JNIEnv*, jobject) { engine.shutdown(); }
extern "C" JNIEXPORT void JNICALL
Java_com_afterline_game_NativeBridge_nativeTouch(JNIEnv*, jobject, jint action, jfloat x, jfloat y) {
    engine.touch(action, x, y);
}
extern "C" JNIEXPORT void JNICALL
Java_com_afterline_game_NativeBridge_nativeAttack(JNIEnv*, jobject) { engine.attack(); }
extern "C" JNIEXPORT void JNICALL
Java_com_afterline_game_NativeBridge_nativeSetSprint(JNIEnv*, jobject, jboolean sprint) {
    engine.setSprint(sprint == JNI_TRUE);
}
extern "C" JNIEXPORT void JNICALL
Java_com_afterline_game_NativeBridge_nativeReset(JNIEnv*, jobject) { engine.reset(); }
extern "C" JNIEXPORT jstring JNICALL
Java_com_afterline_game_NativeBridge_nativeState(JNIEnv* env, jobject) {
    std::string state = engine.state();
    return env->NewStringUTF(state.c_str());
}
