#include "game_folder.h"

#ifdef __ANDROID__

#include <SDL3/SDL.h>
#include <SDL3/SDL_system.h>
#include <jni.h>

#include <cstdio>
#include <string>

namespace mh3u::boot {

std::filesystem::path choose_game_folder() {
    JNIEnv* env = static_cast<JNIEnv*>(SDL_GetAndroidJNIEnv());
    const jobject activity = static_cast<jobject>(SDL_GetAndroidActivity());  // a local reference
    if (!env || !activity) return {};
    const jclass cls = env->GetObjectClass(activity);
    const jmethodID choose = env->GetMethodID(cls, "chooseGameFolder", "()V");
    const jmethodID chosen = choose ? env->GetMethodID(cls, "getChosenGameFolder", "()Ljava/lang/String;") : nullptr;
    std::string path;
    if (choose && chosen) {
        env->CallVoidMethod(activity, choose);
        while (!env->ExceptionCheck()) {
            if (const jstring s = static_cast<jstring>(env->CallObjectMethod(activity, chosen))) {
                if (const char* c = env->GetStringUTFChars(s, nullptr)) {
                    path = c;
                    env->ReleaseStringUTFChars(s, c);
                }
                env->DeleteLocalRef(s);
                break;
            }
            SDL_Delay(100);
        }
    }
    if (env->ExceptionCheck()) {
        env->ExceptionDescribe();
        env->ExceptionClear();
    }
    env->DeleteLocalRef(cls);
    env->DeleteLocalRef(activity);
    std::printf("game folder chosen: %s\n", path.empty() ? "(none)" : path.c_str());
    return path;
}

}  // namespace mh3u::boot

#endif
