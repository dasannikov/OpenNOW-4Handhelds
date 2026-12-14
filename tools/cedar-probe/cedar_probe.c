#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef void *EGLDisplay;
typedef int32_t EGLint;
typedef unsigned int EGLBoolean;

#define EGL_EXTENSIONS 0x3055

static void check_dev(const char *path) {
    int fd_rw = open(path, O_RDWR | O_CLOEXEC);
    if (fd_rw >= 0) {
        printf("[ok]   %-28s open(O_RDWR) succeeded (fd=%d)\n", path, fd_rw);
        close(fd_rw);
        return;
    }
    int rw_err = errno;
    int fd_ro = open(path, O_RDONLY | O_CLOEXEC);
    if (fd_ro >= 0) {
        printf("[warn] %-28s O_RDONLY ok, O_RDWR failed: %s\n", path, strerror(rw_err));
        close(fd_ro);
        return;
    }
    printf("[miss] %-28s unavailable (%s)\n", path, strerror(errno));
}

static void *try_dlopen(const char *name) {
    const char *prefixes[] = {"", "/usr/lib/", "/lib/", "/usr/trimui/lib/"};
    char buf[256];
    for (size_t i = 0; i < sizeof(prefixes) / sizeof(prefixes[0]); ++i) {
        snprintf(buf, sizeof(buf), "%s%s", prefixes[i], name);
        void *handle = dlopen(buf, RTLD_NOW | RTLD_GLOBAL);
        if (handle != NULL) {
            printf("[ok]   dlopen(%s)\n", buf);
            return handle;
        }
    }
    printf("[miss] dlopen(%s): %s\n", name, dlerror());
    return NULL;
}

static void check_sym(void *preferred_handle, const char *name) {
    void *sym = NULL;
    if (preferred_handle != NULL) {
        sym = dlsym(preferred_handle, name);
    }
    if (sym == NULL) {
        sym = dlsym(RTLD_DEFAULT, name);
    }
    printf("  %-28s %s\n", name, sym != NULL ? "FOUND" : "missing");
}

static void probe_egl(void) {
    printf("\n=== EGL DMA-BUF Extension Probe ===\n");
    void *egl = dlopen("libEGL.so.1", RTLD_LAZY);
    if (!egl) {
        egl = dlopen("libEGL.so", RTLD_LAZY);
    }
    if (!egl) {
        printf("[miss] could not dlopen libEGL: %s\n", dlerror());
        return;
    }

    EGLDisplay (*get_display)(void *) =
        (EGLDisplay (*)(void *))dlsym(egl, "eglGetDisplay");
    EGLBoolean (*initialize)(EGLDisplay, EGLint *, EGLint *) =
        (EGLBoolean (*)(EGLDisplay, EGLint *, EGLint *))dlsym(egl, "eglInitialize");
    EGLBoolean (*terminate)(EGLDisplay) =
        (EGLBoolean (*)(EGLDisplay))dlsym(egl, "eglTerminate");
    const char *(*query_string)(EGLDisplay, EGLint) =
        (const char *(*)(EGLDisplay, EGLint))dlsym(egl, "eglQueryString");

    if (!get_display || !initialize || !terminate || !query_string) {
        printf("[miss] core EGL symbols missing\n");
        dlclose(egl);
        return;
    }

    const char *client_exts = query_string(NULL, EGL_EXTENSIONS);
    if (client_exts) {
        printf("EGL client extensions: %s\n", client_exts);
    }

    EGLDisplay dpy = get_display(NULL);
    if (dpy == NULL) {
        printf("[skip] eglGetDisplay(EGL_DEFAULT_DISPLAY) returned NULL\n");
        dlclose(egl);
        return;
    }
    EGLint major = 0, minor = 0;
    if (!initialize(dpy, &major, &minor)) {
        printf("[skip] eglInitialize failed (headless or no active display server)\n");
        dlclose(egl);
        return;
    }
    printf("[ok]   EGL initialized %d.%d\n", major, minor);
    const char *dpy_exts = query_string(dpy, EGL_EXTENSIONS);
    if (dpy_exts) {
        printf("EGL_EXT_image_dma_buf_import:           %s\n",
               strstr(dpy_exts, "EGL_EXT_image_dma_buf_import") ? "YES" : "NO");
        printf("EGL_EXT_image_dma_buf_import_modifiers: %s\n",
               strstr(dpy_exts, "EGL_EXT_image_dma_buf_import_modifiers") ? "YES" : "NO");
    }
    terminate(dpy);
    dlclose(egl);
}

int main(void) {
    printf("=== TG5050 / A523 Device Node Probe ===\n");
    const char *devices[] = {
        "/dev/cedar_dev",
        "/dev/dma_heap/system",
        "/dev/dma_heap/system-uncached",
        "/dev/dma_heap/reserved",
        "/dev/ion",
        "/dev/dri/card0",
        "/dev/dri/renderD128",
    };
    for (size_t i = 0; i < sizeof(devices) / sizeof(devices[0]); ++i) {
        check_dev(devices[i]);
    }

    printf("\n=== CedarC Library Load Probe ===\n");
    const char *libs[] = {
        "libcdc_base.so",
        "libMemAdapter.so",
        "libVE.so",
        "libsbm.so",
        "libfbm.so",
        "libvideoengine.so",
        "libvdecoder.so",
    };
    void *vdecoder = NULL;
    for (size_t i = 0; i < sizeof(libs) / sizeof(libs[0]); ++i) {
        void *h = try_dlopen(libs[i]);
        if (strcmp(libs[i], "libvdecoder.so") == 0) {
            vdecoder = h;
        }
    }

    printf("\n=== CedarC Symbol Resolution ===\n");
    const char *syms[] = {
        "AddVDPlugin",
        "AddVDPluginSingle",
        "CreateVideoDecoder",
        "InitializeVideoDecoder",
        "DestroyVideoDecoder",
        "ResetVideoDecoder",
        "RequestVideoStreamBuffer",
        "SubmitVideoStreamData",
        "DecodeVideoStream",
        "RequestPicture",
        "ReturnPicture",
        "VideoStreamBufferSize",
        "VideoStreamDataSize",
        "SemTimedWait",
    };
    for (size_t i = 0; i < sizeof(syms) / sizeof(syms[0]); ++i) {
        check_sym(vdecoder, syms[i]);
    }

    probe_egl();
    return 0;
}
