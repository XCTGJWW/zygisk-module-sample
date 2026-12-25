#include <android/log.h>
#include "zygisk.hpp"

#define LOG_TAG "hide-loop"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)

class MyMod : public zygisk::ModuleBase {
public:
    void onLoad(zygisk::Api *api, JNIEnv *env) override {
        this->api = api;
        this->env = env;
    }

    void preAppSpecialize(zygisk::AppSpecializeArgs *args) override {
        LOGD("preAppSpecialize run");
        api->setOption(zygisk::Option::DLCLOSE_MODULE_LIBRARY);
        // 后面你把 unmount 代码写在这里
    }

private:
    zygisk::Api *api{};
    JNIEnv *env{};
};

REGISTER_ZYGISK_MODULE(MyMod)
