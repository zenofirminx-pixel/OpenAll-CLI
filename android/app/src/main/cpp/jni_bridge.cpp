#include <jni.h>
#include "xcore.h"
static xemu::Core core;
extern "C" JNIEXPORT jboolean JNICALL Java_com_xemulateur_app_NativeCore_loadGame(JNIEnv*e,jobject,jstring p){auto s=e->GetStringUTFChars(p,nullptr);bool ok=core.LoadGame(s);e->ReleaseStringUTFChars(p,s);return ok;}
extern "C" JNIEXPORT void JNICALL Java_com_xemulateur_app_NativeCore_start(JNIEnv*,jobject){core.Start();}
extern "C" JNIEXPORT void JNICALL Java_com_xemulateur_app_NativeCore_pause(JNIEnv*,jobject){core.Pause();}
