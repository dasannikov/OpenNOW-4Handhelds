#define _GNU_SOURCE
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

typedef void *EGLDisplay;
typedef int32_t EGLint;
typedef unsigned int EGLBoolean;

#define EGL_EXTENSIONS 0x3055

enum {
    CEDAR_CODEC_H264 = 0x115,
    CEDAR_CODEC_H265 = 0x116,
    CEDAR_PIXEL_NV12 = 6,
    CEDAR_RES_UNSUPPORTED = -1,
    CEDAR_RES_OK = 0,
    CEDAR_RES_FRAME_DECODED = 1,
    CEDAR_RES_CONTINUE = 2,
    CEDAR_RES_KEYFRAME_DECODED = 3,
    CEDAR_RES_NO_FRAME_BUFFER = 4,
    CEDAR_RES_NO_BITSTREAM = 5,
    CEDAR_RES_RESOLUTION_CHANGE = 6,
};

typedef struct ScMemOpsS {
    int (*open)(void);
    int (*open2)(void *, void *);
    void (*close)(void);
    int (*total_size)(void);
    void *(*palloc)(int, void *, void *);
    void *(*palloc_no_cache)(int, void *, void *);
    void (*pfree)(void *, void *, void *);
    void (*flush_cache)(void *, int);
    void *(*ve_get_phyaddr)(void *);
    void *(*ve_get_viraddr)(void *);
    void *(*cpu_get_phyaddr)(void *);
    void *(*cpu_get_viraddr)(void *);
    int (*mem_set)(void *, int, size_t);
    int (*mem_cpy)(void *, void *, size_t);
    int (*mem_read)(void *, void *, size_t);
    int (*mem_write)(void *, void *, size_t);
    int (*setup)(void);
    int (*shutdown)(void);
    unsigned int (*get_ve_addr_offset)(void);
    int (*get_debug_info)(char *, int);
    void *(*get_vir_by_fd)(int);
    int (*get_phy_by_fd)(int, void *);
    int (*free_phy_by_fd)(int, unsigned long);
    int (*get_fd_by_vir)(void *);
} ScMemOpsS;

typedef struct CedarVideoStreamInfo {
    int32_t eCodecFormat;
    int32_t nWidth;
    int32_t nHeight;
    int32_t nFrameRate;
    int32_t nFrameDuration;
    int32_t nAspectRatio;
    int32_t bIs3DStream;
    int32_t nCodecSpecificDataLen;
    char *pCodecSpecificData;
    int32_t bSecureStreamFlag;
    int32_t bSecureStreamFlagLevel1;
    int32_t bIsFramePackage;
    int32_t h265ReferencePictureNum;
    int32_t bReOpenEngine;
    int32_t bIsFrameCtsTestFlag;
    uint8_t reserved[32];
} CedarVideoStreamInfo;

typedef struct CedarVConfig {
    int32_t bScaleDownEn;
    int32_t bRotationEn;
    int32_t bSecOutputEn;
    int32_t nHorizonScaleDownRatio;
    int32_t nVerticalScaleDownRatio;
    int32_t nSDWidth;
    int32_t nSDHeight;
    int32_t bAnySizeSD;
    int32_t nSecHorizonScaleDownRatio;
    int32_t nSecVerticalScaleDownRatio;
    int32_t nRotateDegree;
    int32_t bThumbnailMode;
    int32_t eOutputPixelFormat;
    int32_t eSecOutputPixelFormat;
    int32_t bNoBFrames;
    int32_t bDisable3D;
    int32_t bSupportMaf;
    int32_t bDispErrorFrame;
    int32_t nVbvBufferSize;
    int32_t nFrameBufferNum;
    int32_t bSecureosEn;
    int32_t bGpuBufValid;
    int32_t nAlignStride;
    int32_t bIsSoftDecoderFlag;
    int32_t bVirMallocSbm;
    int32_t bSupportPallocBufBeforeDecode;
    int32_t nDeInterlaceHoldingFrameBufferNum;
    int32_t nDisplayHoldingFrameBufferNum;
    int32_t nRotateHoldingFrameBufferNum;
    int32_t nDecodeSmoothFrameBufferNum;
    int32_t bIsTvStream;
    int32_t bAdapteDropFrame;
    ScMemOpsS *memops;
    int32_t eCtlAfbcMode;
    int32_t eCtlIptvMode;
    void *veOpsS;
    void *pVeOpsSelf;
    int32_t bConvertVp910bitTo8bit;
    uint32_t nVeFreq;
    int32_t bCalledByOmxFlag;
    int32_t bSetProcInfoEnable;
    int32_t nSetProcInfoFreq;
    int32_t nChannelNum;
    int32_t nSupportMaxWidth;
    int32_t nSupportMaxHeight;
    int32_t commonConfigFlag;
    int32_t bATMFlag;
    int32_t nLbcLossyComMod;
    uint32_t bIsLossy;
    uint32_t bRcEn;
    uint8_t reserved[64];
} CedarVConfig;

typedef struct CedarVideoStreamDataInfo {
    char *pData;
    int32_t nLength;
    int64_t nPts;
    int64_t nPcr;
    int32_t bIsFirstPart;
    int32_t bIsLastPart;
    int32_t nID;
    int32_t nStreamIndex;
    int32_t bValid;
    uint32_t bVideoInfoFlag;
    void *pVideoInfo;
} CedarVideoStreamDataInfo;

typedef struct CedarVideoPicture {
    int32_t nID;
    int32_t nStreamIndex;
    int32_t ePixelFormat;
    int32_t nWidth;
    int32_t nHeight;
    int32_t nLineStride;
    int32_t nTopOffset;
    int32_t nLeftOffset;
    int32_t nBottomOffset;
    int32_t nRightOffset;
    int32_t nFrameRate;
    int32_t nAspectRatio;
    int32_t bIsProgressive;
    int32_t bTopFieldFirst;
    int32_t bRepeatTopField;
    int64_t nPts;
    int64_t nPcr;
    uint8_t *pData0;
    uint8_t *pData1;
    uint8_t *pData2;
    uint8_t *pData3;
    int32_t bMafValid;
    uint8_t *pMafData;
    int32_t nMafFlagStride;
    int32_t bPreFrmValid;
    int32_t nBufId;
    uintptr_t phyYBufAddr;
    uintptr_t phyCBufAddr;
    void *pPrivate;
    int32_t nBufFd;
    int32_t nBufStatus;
    int32_t bTopFieldError;
    int32_t bBottomFieldError;
    int32_t nColorPrimary;
    int32_t bFrameErrorFlag;
    void *pMetaData;
    int32_t video_full_range_flag;
    int32_t transfer_characteristics;
    int32_t matrix_coeffs;
    uint8_t colour_primaries;
    int32_t nLower2BitBufSize;
    int32_t nLower2BitBufOffset;
    int32_t nLower2BitBufStride;
    int32_t b10BitPicFlag;
    int32_t bEnableAfbcFlag;
    int32_t nBufSize;
    int32_t nAfbcSize;
    int32_t nDebugCount;
} CedarVideoPicture;

#if UINTPTR_MAX == UINT64_MAX
_Static_assert(offsetof(CedarVConfig, eOutputPixelFormat) == 0x30, "CedarVConfig.eOutputPixelFormat offset");
_Static_assert(offsetof(CedarVConfig, memops) == 0x80, "CedarVConfig.memops offset");
_Static_assert(offsetof(CedarVideoPicture, pData0) == 0x50, "CedarVideoPicture.pData0 offset");
_Static_assert(offsetof(CedarVideoPicture, pData1) == 0x58, "CedarVideoPicture.pData1 offset");
_Static_assert(offsetof(CedarVideoPicture, nBufFd) == 0xa8, "CedarVideoPicture.nBufFd offset");
#endif

static uint64_t now_us(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000ull + (uint64_t)(ts.tv_nsec / 1000);
}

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
    const char *prefixes[] = {"", "/usr/lib/", "/usr/lib64/", "/lib/", "/usr/trimui/lib/"};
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

static void *resolve_sym(void *preferred_handle, const char *name) {
    void *sym = NULL;
    if (preferred_handle != NULL) {
        sym = dlsym(preferred_handle, name);
    }
    if (sym == NULL) {
        sym = dlsym(RTLD_DEFAULT, name);
    }
    return sym;
}

static void check_sym(void *preferred_handle, const char *name) {
    void *sym = resolve_sym(preferred_handle, name);
    printf("  %-28s %s\n", name, sym != NULL ? "FOUND" : "missing");
}

static void check_cedarc_plugins(void) {
    printf("\n=== CedarC Config & Plugin Scan ===\n");
    FILE *conf = fopen("/etc/cedarc.conf", "r");
    if (conf != NULL) {
        char line[256];
        printf("[ok]   /etc/cedarc.conf:\n");
        while (fgets(line, sizeof(line), conf) != NULL) {
            if (line[0] != '#' && line[0] != '\n') {
                printf("  %s", line);
            }
        }
        fclose(conf);
    } else {
        printf("[miss] /etc/cedarc.conf (%s)\n", strerror(errno));
    }

    const char *dirs[] = {"/usr/lib", "/usr/lib64"};
    for (size_t i = 0; i < sizeof(dirs) / sizeof(dirs[0]); ++i) {
        DIR *d = opendir(dirs[i]);
        if (!d) {
            continue;
        }
        struct dirent *ent;
        while ((ent = readdir(d)) != NULL) {
            if (strncmp(ent->d_name, "libaw", 5) == 0 && strstr(ent->d_name, ".so") != NULL) {
                printf("  plugin: %s/%s\n", dirs[i], ent->d_name);
            }
        }
        closedir(d);
    }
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

/* Valid 64x64 Baseline H.264 Annex-B access unit (SPS + PPS + IDR). */
static const uint8_t SAMPLE_H264_AU[] = {
    0x00, 0x00, 0x00, 0x01, 0x67, 0x42, 0xc0, 0x0a, 0xd9, 0x04, 0x26, 0xc0,
    0x44, 0x00, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x03, 0x00, 0xc8, 0x3c,
    0x48, 0x99, 0x20, 0x00, 0x00, 0x00, 0x01, 0x68, 0xcb, 0x83, 0xcb, 0x20,
    0x00, 0x00, 0x01, 0x65, 0x88, 0x84, 0x0a, 0xf2, 0x62, 0x80, 0x01, 0x79,
    0x39, 0x39, 0x3a, 0xeb, 0xae, 0xba, 0xeb, 0xae, 0xba, 0xeb, 0xae, 0xbc,
};

static size_t find_start_code(const uint8_t *buf, size_t len, size_t pos, size_t *sc_len) {
    for (size_t i = pos; i + 3 < len; ++i) {
        if (buf[i] == 0 && buf[i + 1] == 0) {
            if (buf[i + 2] == 1) {
                *sc_len = 3;
                return i;
            }
            if (i + 4 <= len && buf[i + 2] == 0 && buf[i + 3] == 1) {
                *sc_len = 4;
                return i;
            }
        }
    }
    *sc_len = 0;
    return len;
}

static int run_decode_probe(void *vdecoder, void *memadapter, const char *h264_path) {
    printf("\n=== CedarC H.264 Decode & DMA-BUF Probe ===\n");
    if (vdecoder == NULL) {
        printf("[fail] libvdecoder.so not loaded\n");
        return 1;
    }

    void (*add_vd_plugin)(void) = (void (*)(void))resolve_sym(vdecoder, "AddVDPlugin");
    void *(*create_dec)(void) = (void *(*)(void))resolve_sym(vdecoder, "CreateVideoDecoder");
    void (*destroy_dec)(void *) = (void (*)(void *))resolve_sym(vdecoder, "DestroyVideoDecoder");
    int (*init_dec)(void *, CedarVideoStreamInfo *, CedarVConfig *) =
        (int (*)(void *, CedarVideoStreamInfo *, CedarVConfig *))resolve_sym(vdecoder, "InitializeVideoDecoder");
    int (*decode_stream)(void *, int, int, int, int64_t) =
        (int (*)(void *, int, int, int, int64_t))resolve_sym(vdecoder, "DecodeVideoStream");
    int (*req_buf)(void *, int, char **, int *, char **, int *, int) =
        (int (*)(void *, int, char **, int *, char **, int *, int))resolve_sym(vdecoder, "RequestVideoStreamBuffer");
    int (*sub_data)(void *, CedarVideoStreamDataInfo *, int) =
        (int (*)(void *, CedarVideoStreamDataInfo *, int))resolve_sym(vdecoder, "SubmitVideoStreamData");
    CedarVideoPicture *(*req_pic)(void *, int) =
        (CedarVideoPicture *(*)(void *, int))resolve_sym(vdecoder, "RequestPicture");
    int (*ret_pic)(void *, CedarVideoPicture *) =
        (int (*)(void *, CedarVideoPicture *))resolve_sym(vdecoder, "ReturnPicture");
    ScMemOpsS *(*get_memops)(void) =
        (ScMemOpsS *(*)(void))resolve_sym(memadapter, "MemAdapterGetOpsS");

    if (!create_dec || !destroy_dec || !init_dec || !decode_stream || !req_buf || !sub_data || !req_pic || !ret_pic) {
        printf("[fail] required libvdecoder symbols missing\n");
        return 1;
    }

    if (add_vd_plugin) {
        add_vd_plugin();
    }

    uint8_t *file_buf = NULL;
    size_t file_len = 0;
    if (h264_path != NULL) {
        FILE *fp = fopen(h264_path, "rb");
        if (!fp) {
            printf("[fail] fopen(%s): %s\n", h264_path, strerror(errno));
            return 1;
        }
        fseek(fp, 0, SEEK_END);
        long sz = ftell(fp);
        fseek(fp, 0, SEEK_SET);
        if (sz <= 0 || sz > 64 * 1024 * 1024) {
            printf("[fail] invalid file size %ld\n", sz);
            fclose(fp);
            return 1;
        }
        file_buf = malloc((size_t)sz);
        if (!file_buf || fread(file_buf, 1, (size_t)sz, fp) != (size_t)sz) {
            printf("[fail] read %s failed\n", h264_path);
            free(file_buf);
            fclose(fp);
            return 1;
        }
        file_len = (size_t)sz;
        fclose(fp);
    }

    void *dec = create_dec();
    if (!dec) {
        printf("[fail] CreateVideoDecoder returned NULL\n");
        free(file_buf);
        return 1;
    }

    CedarVideoStreamInfo sinfo;
    memset(&sinfo, 0, sizeof(sinfo));
    sinfo.eCodecFormat = CEDAR_CODEC_H264;
    sinfo.nWidth = h264_path ? 1280 : 64;
    sinfo.nHeight = h264_path ? 720 : 64;
    sinfo.bIsFramePackage = 1;

    CedarVConfig cfg;
    memset(&cfg, 0, sizeof(cfg));
    cfg.eOutputPixelFormat = CEDAR_PIXEL_NV12;
    cfg.bNoBFrames = 1;
    cfg.bDisable3D = 1;
    cfg.bDispErrorFrame = 1;
    cfg.nVbvBufferSize = 4 * 1024 * 1024;
    cfg.nFrameBufferNum = 4;
    cfg.nDisplayHoldingFrameBufferNum = 2;
    cfg.nAlignStride = 16;

    int rc = init_dec(dec, &sinfo, &cfg);
    if (rc < 0) {
        printf("[fail] InitializeVideoDecoder returned %d\n", rc);
        destroy_dec(dec);
        free(file_buf);
        return 1;
    }
    printf("[ok]   InitializeVideoDecoder succeeded (memops=%p)\n", (void *)cfg.memops);
    ScMemOpsS *memops = cfg.memops ? cfg.memops : (get_memops ? get_memops() : NULL);

    int frames_decoded = 0;
    uint64_t total_us = 0;
    size_t pos = 0;
    int au_index = 0;
    int max_iters = h264_path ? 10000 : 1;

    while (au_index < max_iters) {
        const uint8_t *au = SAMPLE_H264_AU;
        size_t au_len = sizeof(SAMPLE_H264_AU);

        if (file_buf != NULL) {
            if (pos >= file_len) {
                break;
            }
            size_t sc0 = 0;
            size_t start = find_start_code(file_buf, file_len, pos, &sc0);
            if (start >= file_len || sc0 == 0) {
                break;
            }
            size_t next = start + sc0;
            /* Group SPS(7)/PPS(8) with the following slice NAL into one access unit. */
            while (next < file_len) {
                size_t sc1 = 0;
                size_t nal_end = find_start_code(file_buf, file_len, next, &sc1);
                uint8_t nal_type = file_buf[next] & 0x1f;
                if (nal_type >= 1 && nal_type <= 5) {
                    next = nal_end;
                    break;
                }
                if (nal_end >= file_len || sc1 == 0) {
                    next = file_len;
                    break;
                }
                next = nal_end + sc1;
            }
            au = file_buf + start;
            au_len = next - start;
            pos = next;
        }

        uint64_t t0 = now_us();
        char *buf = NULL, *ring = NULL;
        int buf_sz = 0, ring_sz = 0;
        if (req_buf(dec, (int)au_len, &buf, &buf_sz, &ring, &ring_sz, 0) != 0 || !buf) {
            printf("[warn] RequestVideoStreamBuffer failed at AU %d\n", au_index);
            break;
        }
        size_t first = (size_t)buf_sz < au_len ? (size_t)buf_sz : au_len;
        memcpy(buf, au, first);
        if (first < au_len && ring) {
            memcpy(ring, au + first, au_len - first);
        }

        CedarVideoStreamDataInfo dinfo;
        memset(&dinfo, 0, sizeof(dinfo));
        dinfo.pData = buf;
        dinfo.nLength = (int32_t)au_len;
        dinfo.nPts = (int64_t)au_index * 16667;
        dinfo.bIsFirstPart = 1;
        dinfo.bIsLastPart = 1;
        dinfo.bValid = 1;
        if (sub_data(dec, &dinfo, 0) != 0) {
            printf("[fail] SubmitVideoStreamData failed at AU %d\n", au_index);
            break;
        }

        for (int step = 0; step < 16; ++step) {
            int dr = decode_stream(dec, 0, 0, 0, dinfo.nPts);
            if (dr == CEDAR_RES_OK || dr == CEDAR_RES_NO_BITSTREAM) {
                break;
            }
            if (dr == CEDAR_RES_UNSUPPORTED || dr < 0) {
                printf("[fail] DecodeVideoStream returned %d\n", dr);
                break;
            }
        }
        /* Flush EOS once when running the single embedded sample AU so Picture is emitted immediately. */
        if (h264_path == NULL) {
            decode_stream(dec, 1, 0, 0, dinfo.nPts);
        }

        CedarVideoPicture *pic = NULL;
        while ((pic = req_pic(dec, 0)) != NULL) {
            uint64_t dt = now_us() - t0;
            total_us += dt;
            int fd_vir = (memops && memops->get_fd_by_vir && pic->pData0) ? memops->get_fd_by_vir(pic->pData0) : -1;
            ptrdiff_t uv_off = (pic->pData0 && pic->pData1) ? (pic->pData1 - pic->pData0) : -1;
            if (frames_decoded < 3) {
                off_t dma_sz = (pic->nBufFd > 0) ? lseek(pic->nBufFd, 0, SEEK_END) : -1;
                struct stat st;
                int st_ok = (pic->nBufFd > 0 && fstat(pic->nBufFd, &st) == 0);
                printf("[pic #%d] %dx%d stride=%d crop=(%d,%d,%d,%d) fmt=%d pts=%lld\n"
                       "          pData0=%p pData1=%p uv_off=%td nBufFd=%d get_fd_by_vir=%d "
                       "dma_lseek=%lld fstat_ok=%d nBufSize=%d dt=%llu us\n",
                       frames_decoded, pic->nWidth, pic->nHeight, pic->nLineStride,
                       pic->nLeftOffset, pic->nTopOffset, pic->nRightOffset, pic->nBottomOffset,
                       pic->ePixelFormat, (long long)pic->nPts,
                       (void *)pic->pData0, (void *)pic->pData1, uv_off,
                       pic->nBufFd, fd_vir, (long long)dma_sz, st_ok, pic->nBufSize,
                       (unsigned long long)dt);
            }
            ret_pic(dec, pic);
            frames_decoded++;
        }
        au_index++;
    }

    if (frames_decoded > 0) {
        printf("[ok]   decoded %d picture(s), avg submit-to-pic=%.1f us\n",
               frames_decoded, (double)total_us / (double)frames_decoded);
    } else {
        printf("[warn] 0 pictures emitted (AUs submitted: %d)\n", au_index);
    }

    destroy_dec(dec);
    free(file_buf);
    return frames_decoded > 0 ? 0 : 1;
}

int main(int argc, char **argv) {
    int do_decode = 0;
    const char *h264_path = NULL;
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--decode") == 0) {
            do_decode = 1;
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                h264_path = argv[++i];
            }
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("Usage: %s [--decode [file.h264]]\n", argv[0]);
            return 0;
        }
    }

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
    void *memadapter = NULL;
    for (size_t i = 0; i < sizeof(libs) / sizeof(libs[0]); ++i) {
        void *h = try_dlopen(libs[i]);
        if (strcmp(libs[i], "libvdecoder.so") == 0) {
            vdecoder = h;
        } else if (strcmp(libs[i], "libMemAdapter.so") == 0) {
            memadapter = h;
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
        "GetVideoStreamInfo",
        "GetVideoFbmBufInfo",
        "VideoStreamBufferSize",
        "VideoStreamDataSize",
        "MemAdapterGetOpsS",
        "SemTimedWait",
    };
    for (size_t i = 0; i < sizeof(syms) / sizeof(syms[0]); ++i) {
        check_sym(vdecoder, syms[i]);
    }

    check_cedarc_plugins();
    probe_egl();

    if (do_decode) {
        return run_decode_probe(vdecoder, memadapter, h264_path);
    }
    return 0;
}
