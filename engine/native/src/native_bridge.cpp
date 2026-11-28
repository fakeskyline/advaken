#include <jni.h>
#include <android/log.h>
#include <GLES3/gl3.h>
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,"Advaken",__VA_ARGS__)
extern "C" JNIEXPORT void JNICALL Java_app_advaken_runtime_NativeEngine_nativeSurfaceCreated(JNIEnv*,jobject){LOGI("GLES surface initialized");glClearColor(.08f,.09f,.12f,1.f);}
extern "C" JNIEXPORT void JNICALL Java_app_advaken_runtime_NativeEngine_nativeResize(JNIEnv*,jobject,jint w,jint h){glViewport(0,0,w,h);}
extern "C" JNIEXPORT void JNICALL Java_app_advaken_runtime_NativeEngine_nativeFrame(JNIEnv*,jobject){glClear(GL_COLOR_BUFFER_BIT);}
