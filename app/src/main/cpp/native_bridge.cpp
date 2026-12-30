#include <jni.h>
#include "engine/Engine.h"

namespace { afterline::Engine engine; }

extern "C" JNIEXPORT void JNICALL
Java_com_afterline_game_NativeBridge_nativeInit(JNIEnv*, jobject, jint width, jint height) {
    engine.initialize(width, height);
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
