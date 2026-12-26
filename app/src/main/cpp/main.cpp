#include <android/log.h>
#include <android_native_app_glue.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <android_native_app_glue.h>
#include <algorithm>
#include <cstdlib>
#include "graphics/QualitySettings.h"

#define LOG_TAG "MatrixChosenOne"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

struct Engine {
    EGLDisplay display = EGL_NO_DISPLAY;
    EGLSurface surface = EGL_NO_SURFACE;
    EGLContext context = EGL_NO_CONTEXT;
    int width = 0;
    int height = 0;
    bool ready = false;
    matrix::GraphicsSettings graphics = matrix::settingsFor(matrix::GraphicsPreset::High);
};

static bool initDisplay(Engine& e, ANativeWindow* window) {
    e.display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (e.display == EGL_NO_DISPLAY || !eglInitialize(e.display, nullptr, nullptr)) return false;
    const EGLint attrs[] = {
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24, EGL_NONE
    };
    EGLConfig config{};
    EGLint count = 0;
    if (!eglChooseConfig(e.display, attrs, &config, 1, &count) || count == 0) return false;
    const EGLint ctxAttrs[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
    e.context = eglCreateContext(e.display, config, EGL_NO_CONTEXT, ctxAttrs);
    e.surface = eglCreateWindowSurface(e.display, config, window, nullptr);
    if (e.context == EGL_NO_CONTEXT || e.surface == EGL_NO_SURFACE) return false;
    if (!eglMakeCurrent(e.display, e.surface, e.surface, e.context)) return false;
    eglQuerySurface(e.display, e.surface, EGL_WIDTH, &e.width);
    eglQuerySurface(e.display, e.surface, EGL_HEIGHT, &e.height);
    glViewport(0, 0, e.width, e.height);
    e.ready = true;
    LOGI("OpenGL ES %s initialized (%dx%d); preset=%d",
         glGetString(GL_VERSION), e.width, e.height, static_cast<int>(e.graphics.preset));
    return true;
}

static void shutdownDisplay(Engine& e) {
    if (e.display != EGL_NO_DISPLAY) {
        eglMakeCurrent(e.display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (e.context != EGL_NO_CONTEXT) eglDestroyContext(e.display, e.context);
        if (e.surface != EGL_NO_SURFACE) eglDestroySurface(e.display, e.surface);
        eglTerminate(e.display);
    }
    e = Engine{};
}

static void handleCommand(android_app* app, int32_t cmd) {
    auto* engine = static_cast<Engine*>(app->userData);
    if (cmd == APP_CMD_INIT_WINDOW && app->window) {
        if (!initDisplay(*engine, app->window)) LOGE("EGL initialization failed");
    } else if (cmd == APP_CMD_TERM_WINDOW) {
        shutdownDisplay(*engine);
    }
}

void android_main(android_app* app) {
    app_dummy();
    Engine engine;
    app->userData = &engine;
    app->onAppCmd = handleCommand;
    while (!app->destroyRequested) {
        int events = 0;
        android_poll_source* source = nullptr;
        while (ALooper_pollOnce(engine.ready ? 0 : -1, nullptr, &events,
                                reinterpret_cast<void**>(&source)) >= 0) {
            if (source) source->process(app, source);
            if (app->destroyRequested) break;
        }
        if (engine.ready) {
            glViewport(0, 0, engine.width, engine.height);
            glClearColor(0.015f, 0.025f, 0.045f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            eglSwapBuffers(engine.display, engine.surface);
        }
    }
    shutdownDisplay(engine);
}
