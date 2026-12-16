# `OpenNOW-4Handhelds` Porting Plan for Trimui Smart Pro S (`opennow-trimui`)

## 1. Context & Target Hardware

**Goal:** Port the native Rust GeForce NOW client ([OpenCloudGaming/OpenNOW-4Handhelds](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds), MIT) to the **Trimui Smart Pro S (TG5050)** handheld, starting with a `cargo-zigbuild` software-decoded MVP and upgrading to Allwinner CedarX (`libcedarc` / `libvdecoder`) hardware decoding with zero-copy `DMA-BUF` → `EGLImage`.

* **Target Device (Trimui Smart Pro S / TG5050):**
  * **SoC:** Allwinner A523 (8× Cortex-A55, `aarch64`)
  * **GPU:** Mali-G57 MC1
  * **RAM & Display:** 1 GB LPDDR4X (~960 MB usable), 1280×720 (16:9), Wi-Fi 6
  * **OS:** Stock (Linux 5.15) or KNULLI (KMS/DRM, OpenGL ES 3.2)
* **Development Environment (Current Apple M1 Host Status):**
  * Installed: `rustc 1.100.0` & `cargo 1.100.0` (Homebrew at `/opt/homebrew/bin`), `rustup 1.29.3` (`~/.cargo/bin`) with `aarch64-apple-darwin` and `aarch64-unknown-linux-gnu` installed, `zig 0.17.1`, `cargo-zigbuild 0.24.1`, `orb` / `docker` (OrbStack).
  * **Critical PATH & CMake Gotchas (Handled in `build.sh`):**
    * Homebrew's `/opt/homebrew/bin/rustc` precedes `~/.cargo/bin` in `PATH`; `build.sh` prepends `$HOME/.cargo/bin` automatically.
    * On macOS, `sdl2-sys` CMake picks up `/opt/homebrew/include/X11` unless isolated; `build.sh` sets `PKG_CONFIG_LIBDIR=/nonexistent`, `PKG_CONFIG_PATH=""`, and `SDL2_TOOLCHAIN` (`CMAKE_FIND_ROOT_PATH=/nonexistent`, `CMAKE_IGNORE_PREFIX_PATH=/opt/homebrew;/usr/local;/opt/X11`).

---

## 2. `OpenNOW-4Handhelds` Codebase Audit

### 2.1. Three-Component Architecture

* **`opennow-core/`** — Rust binary handling GeForce NOW authentication, catalog, store browsing, and session setup. Built with `--no-default-features`, it avoids desktop keyrings and stores sessions privately. Portable to Trimui as-is.
* **`opennow-streamer/` (`opennow-streamer-ffi` → `libopennow_streamer_ffi.so`)** — Rust `cdylib` loaded at runtime via `libloading` (`dlopen`), owning `str0m` WebRTC, NVST transport, Opus audio, video decoding, and GPU frame presentation.
* **`opennow-handheld/`** — Rust binary driving a fullscreen OpenGL ES 2 UI (`src/gl.rs` custom SDF shader, bundled `Nunito-Variable.ttf` + `swash` + `resvg`), dynamically loading system `libSDL2-2.0.so.0` via `libloading` (`src/sdl.rs`, overridable via `OPENNOW_SDL2`). Zero link-time SDL2 coupling.

### 2.2. Already Trimui-Friendly Features

* **16:9 / 1280×720 UI scaling:** `opennow-handheld/src/theme.rs` (`set_canvas_for_display`) scales the 640×480 design canvas uniformly to widescreen displays (at `1280×720`, logical canvas becomes `853.3×480` at 1.5× scale).
* **Zero-copy `DMA-BUF` → `EGLImage` → GLES 3.0 presenter:** `opennow-streamer/crates/opennow-streamer-platform-linux/src/frame_producer/gles.rs` **already implements** `EGL_EXT_image_dma_buf_import` (`EGL_LINUX_DMA_BUF_EXT`, `DRM_FORMAT_NV12`, `GL_TEXTURE_EXTERNAL_OES`, plus a Mali chroma byte-sampling workaround) as well as CPU NV12/P010 texture upload fallback.
* **Pluggable `VideoDecoder` trait:** `opennow-streamer-platform-linux/src/video/mod.rs` defines `VideoDecoder` (`decode`, `poll`, `flush`, `take_format_change`) returning `DecodedVideoFrame` (either CPU `FramePlane` or zero-copy `DmaBufFrame`). Rockchip MPP (`src/video/mpp.rs`) is loaded dynamically via `libloading`, providing a direct blueprint for Allwinner CedarX (`src/video/cedarc.rs`).
* **Battery & clock:** `opennow-handheld/src/system.rs` already reads standard Linux `/sys/class/power_supply/*/capacity` and `localtime_r`.

### 2.3. RK3326 / dArkOS Specifics to Adapt for Trimui Smart Pro S

* **`build.sh`:** Hardcodes `glibc="2.36"` (dArkOS) and copies Rockchip blobs (`librockchip_mpp.so.*`, `librockchip_vpu.so.*`) from `third_party/`. Must parameterize `glibc` for Trimui Stock/KNULLI and drop Rockchip `.so` files.
* **`opennow-handheld/stream.json`:** Defaults to `"resolution": "1024x768"`, `"aspectRatio": "4:3"` (R36S) → update defaults to `"1280x720"`, `"16:9"`.
* **`opennow-handheld/src/settings.rs`:**
  * `Profile::fallback()` defaults to empty `resolution` and `30` fps.
  * When the configured resolution is absent from the GeForce NOW account's entitled list (lines 188–201), it falls back to `resolutions.first()` (often 4:3 `1024x768`) instead of preferring `1280x720`.
  * `render_choices()` hardcodes `"640x480"` at index 0.
  * `load()` (line 273) unconditionally overrides `profile.vsync = true;` regardless of `stream.json` (`"vsync": false`).
* **`opennow-handheld/src/main.rs`:** Desktop `--window` mode (line 374) uses `(960, 720)` (4:3) instead of `(1280, 720)` (16:9).
* **`opennow-handheld/OpenNOW.sh`:** Looks only in dArkOS PortMaster folders and runs `chmod a+rw /dev/vpu_service` (RK3326). Must support KNULLI PortMaster (`/userdata/system/.local/share/PortMaster`, `/userdata/roms/ports`) and Stock Trimui paths (`/mnt/SDCARD/Apps/...`, `/usr/trimui/lib`), and inspect `/dev/cedar_dev` / `/dev/dma_heap` instead of `/dev/vpu_service`.
* **Software decode fallback catch (`build.sh` / `session.rs` / `runtime.rs`):** `build.sh` builds `opennow-streamer-ffi` with default features (no `linux-ffmpeg`). Without Rockchip MPP or `linux-ffmpeg`, `opennow-streamer-platform-linux` has no in-process software decoder, triggering `HostCommand::FallbackLinux` in `opennow-streamer-platform/src/runtime.rs` (`OpenH264/SDL`). For the Trimui MVP, verify whether `OpenH264/SDL` presents cleanly inside the embedded GLES window or wire an in-process `OpenH264` `VideoDecoder` backend (already compiled from source in workspace dependencies) or `linux-ffmpeg` in `opennow-streamer-platform-linux` so software decoding feeds `gles.rs` seamlessly.
* **Audio runtime deps (`opennow-streamer-platform-linux/src/audio.rs`):** Supports PipeWire → ALSA and dynamically loads `libopus.so.0` + `libasound.so.2`. Verify `libopus.so.0` exists on Trimui firmware; if missing, bundle or statically link the already-vendored `audiopus-sys`.
* **Direct KMS overlay (`drm_scanout.rs`):** Contains Rockchip RGA rotation (`RGA_ROTATE_90`/`270`) assumptions for portrait panels; keep GLES presentation as default on Trimui unless KMS overlay scanout is explicitly verified on A523.
* **Shortcuts & input:** `OpenNOW-4Handhelds` uses `FN` or `Select + X` for the session menu and `Start + Select` to quit from the menu; verify Trimui's `MENU` button mapping via `gamecontrollerdb.txt` / evdev.

---

## 3. Porting Strategy & Architecture Decisions

1. **Minimal upstream diff (PR-ready per `AGENTS.md`):** Keep `opennow-core` untouched, keep existing R36S / RK3326 / dArkOS defaults intact, and structure changes so they can be cherry-picked cleanly into two upstream PRs (`PR 1`: display-aware resolution/aspect-ratio + multi-target build/launcher; `PR 2`: Allwinner CedarX `video/cedarc.rs` backend). Keep local docs (`plan.md`, `AGENTS.md`, `docs/device-tg5050.md`) in separate commits.
2. **Cross-compilation:** Use `cargo-zigbuild` (with `~/.cargo/bin` first in `PATH`) for fast macOS → `aarch64-unknown-linux-gnu.<glibc>` builds, keeping an OrbStack `linux/arm64` container as fallback if any C sys-crate (`openh264`, `audiopus-sys`, `ffmpeg-sys-next`) fails under `zig cc`.
3. **Stage 2 (`libcedarc`) integration:** Follow the `mpp.rs` dynamic-loading pattern plus hardware findings from `refs/moonlight-tsp` (loading `libvdecoder.so`/`libvideoengine.so` via `dlopen(..., RTLD_GLOBAL)` + `AddVDPluginSingle`, checking A523 for the SBM PPS-suffix flush and `SemTimedWait` polling bug via a thin C shim if needed), outputting `DecodedVideoFrame::DmaBuf` directly into `frame_producer/gles.rs`.
4. **Optional desktop smoke checks:** `opennow-handheld` + `opennow-streamer-ffi` can also be tested locally on macOS (`OPENNOW_SDL2=/opt/homebrew/lib/libSDL2-2.0.0.dylib` + `opennow-streamer-platform-macos`) when iterating on UI or GeForce NOW auth flows without the handheld.

---

## 4. Phased Milestones

### M1 — Toolchain Setup & Trimui Smart Pro S (TG5050) SSH Reconnaissance
* [x] Install `zig` (`0.17.1`) and `cargo-zigbuild` (`0.24.1`), put `~/.cargo/bin` ahead of `/opt/homebrew/bin` in `build.sh`, and verify cross-builds (`./build.sh trimui` and `./build.sh`).
* [x] Probe Trimui Smart Pro S over SSH (Stock OS `5.15.147` / Buildroot `2022.05` at `10.0.0.29`):
  * Kernel & `glibc`: `Linux Longan 5.15.147 #82 SMP PREEMPT aarch64`, `ldd (GNU) 2.33` (`/lib/libc-2.33.so`, compatible with `OPENNOW_GLIBC=2.31` or `2.33`).
  * GPU & SDL2: `/dev/mali0` (`mali_kbase` `r42p0`), `/dev/dri/card0` (`sunxi-drm`, `card0-DSI-1`: `1280x720 720x1280`, `rotate=1`), `/dev/fb0` (`1280,1440` 32bpp), `/usr/lib/libmali.so.0.32.0` (`r32p0`, exports `EGL_EXT_image_dma_buf_import` + `GL_OES_EGL_image_external`), `/usr/lib/libEGL.so.1`, `/usr/lib/libGLESv2.so.2`, `/usr/lib/libSDL2-2.0.so.0.3200.6` (`KMSDRM`, `offscreen`, `dummy`).
  * CedarC & Video devices: `/dev/cedar_dev` (`sunxi-cedar 1.1` + IOMMU), `/dev/dma_heap/{system,reserved}`, `/usr/lib/{libvdecoder,libvideoengine,libcdc_base,libsbm,libfbm,libVE,libMemAdapter}.so` (stripped, no DWARF; `libcdc_base.so` exports `SemTimedWait`); **no `/dev/video*` V4L2 M2M nodes** on Stock OS.
  * Input, audio, Wi-Fi & apps: `"TRIMUI Player1"` (`045e:028e` on `event4`/`js0`), ALSA `audiocodec` + `libopus.so.0.8.0` + `libasound.so.2.0.0`, `wlan0` (`aic8800_fdrv`) `Power save: on`, `/usr/trimui/apps/<App>/` (`config.json` + `launch.sh`), `/mnt/UDISK/Apps/`.
* [x] **M1 Deliverable:** [docs/device-tg5050.md](docs/device-tg5050.md) locking exact `glibc` (`2.33`) and system library inventory.

### M2 — 720p / 16:9 Resolution & Aspect Ratio + Software-Decode MVP
* [x] **Display-aware 720p / 16:9 Resolution & Aspect Ratio configuration (preserving R36S 4:3 defaults):**
  * `opennow-handheld/src/settings.rs`: infer default resolution and aspect ratio from the detected display (`window.width × window.height`) via `choose_default_resolution()` / `aspect_for_display()` (keeping 4:3 defaults on 4:3 panels and picking `1280x720` / `16:9` on 16:9 panels); add display size alongside `"640x480"` and `"native"` in `render_choices()`; remove the hardcoded `profile.vsync = true;` override so `stream.json` VSync is respected; added 6 unit tests.
  * `opennow-handheld/src/app.rs` & `main.rs`: pass display dimensions to `App::new(display)` and `settings::load(display)`; update desktop `--window` default from `(960, 720)` to `(1280, 720)` (plus `--size WxH`).
  * Added `opennow-handheld/stream.trimui.json` (`1280x720`, `16:9`, `60` fps, `vsync: false`) without modifying R36S `opennow-handheld/stream.json`.
* [x] Add multi-target support to `build.sh` (`./build.sh` keeps R36S default `build/`; `./build.sh trimui` builds `build-trimui/` with `OPENNOW_GLIBC` defaulting to `2.31`, omits Rockchip `.so` blobs & `rockchip-mpp` licenses via `scripts/collect_licenses.py --no-bundled-licenses`, and ships `stream.trimui.json` as `stream.json`); verified both cross-builds.
* [x] Wire in-process bundled `OpenH264` software H.264 decoding (`MediaSession::spawn_embedded_openh264` → `LinuxGpuFrameProducer` → `frame_producer/gles.rs`) in `opennow-streamer-platform/src/media.rs` and `linux_backend.rs` (including unit tests and `cargo zigbuild --tests`).
* [x] Audio confirmed to use vendored static `audiopus_sys` in `spawn_embedded_openh264` (and `libopus.so.0` check remains only for `LinuxSession` hardware path in M3).
* [x] Update `opennow-handheld/OpenNOW.sh` additively (KNULLI & Stock Trimui PortMaster paths, `/dev/cedar_dev` + `/dev/dma_heap/*` alongside `/dev/vpu_service`, `/usr/trimui/lib`), and add `scripts/deploy.sh` (Dropbear `tar`-over-SSH fallback, Stock `MainUI` `config.json`/`launch.sh` with `TRIMUI Player1` `SDL_GAMECONTROLLERCONFIG`).
* [x] Enable `rustls-tls-webpki-roots` alongside `rustls-tls-native-roots` on `tungstenite` in `opennow-streamer/Cargo.toml` so RTSPS signaling succeeds on Buildroot/Stock OS images with empty `/etc/ssl/certs`.
* [x] Local macOS desktop smoke test (`1280×720` 16:9 and `640×480` 4:3) via Homebrew SDL2 + desktop OpenGL 2.1 fallback in `opennow-handheld/src/sdl.rs`.
* [x] **M2 Exit Criteria (on physical device — Dragon's Dogma 2):** Verified fullscreen `1280×720` `KMSDRM` + Mali-G57 GLES 3.2 UI, GeForce NOW auth & 139-game library, live 720p60 NVST stream (`10,509` frames over `184s`), `~142 MB` total RSS (`130 MB` `opennow-handheld` + `12 MB` `opennow-core`, `578 MB` free), and corrected `TRIMUI Player1` A/B/X/Y mapping; observed OpenH264 CPU decode bottleneck (`local compressed-video queue reached capacity; waiting for a fresh keyframe`) motivating M3 CedarX.

### M3 — Hardware Video Decoder: Allwinner CedarX (`libcedarc` / `libvdecoder`) + Zero-Copy `DMA-BUF` → `EGLImage`
* [x] Add H.264 decode, `_Static_assert` ABI checks, `nBufFd` / `get_fd_by_vir` / `uv_offset` inspection, and µs latency timing to `tools/cedar-probe` (cross-compiled to `build-trimui/cedar-probe`).
* [x] Run `tools/cedar-probe --decode` on physical A523 hardware:
  * Verified exact `sun55iw3p1` CedarC struct ABI (`_Static_assert`) against Stock `/usr/lib/libvdecoder.so`.
  * Tested 60-frame 720p60 H.264 decode: `367.1 fps` unpaced (`163.4 ms` for 60 frames), `1280x720` NV12 (`stride=1280`, `uv_off=921600`), valid DMA-BUF export (`nBufFd=8/9/10`, `get_fd_by_vir=8/9/10`, `dma_lseek=1384448`, `fstat_ok=1`, `nBufSize=1382400`).
  * Benchmarked paced 60 fps submit-to-picture latency: baseline `0, 2, 0, 2` batching had `lag=2..3` and `51.0 ms` E2E (`44.1 ms` with `SemTimedWait` alone); enabling Miracast/IPTV low-latency config (`commonConfigFlag=1`, `eCtlIptvMode=2`, `holding=0`) + `SemTimedWait` futex-wake interpose dropped lag to **`lag=0`** and E2E latency to **`7.9 ms`** (`7925.5 us`, 60/60 frames; PPS suffix not needed).
* [x] Implement `opennow-streamer-platform-linux/src/video/cedarc_ffi.rs` and `cedarc.rs` (`DecoderBackend::CedarC`) with dynamic `dlopen(..., RTLD_GLOBAL)` loading (`AddVDPluginSingle` for `libawh264.so`/`libawh265.so`), Miracast/IPTV 0-lag config, `SemTimedWait` futex-wake interpose (exported from `opennow-streamer-ffi` and loaded `RTLD_GLOBAL` by `opennow-handheld`), zero-copy `DecodedVideoFrame::DmaBuf` (`NV12` → `frame_producer/gles.rs` `EGL_EXT_image_dma_buf_import`), and CPU NV12 fallback.
* [x] Register `DecoderBackend::CedarC` ahead of `Mpp` / `V4l2` in `session.rs`, `capability.rs`, `linux_backend.rs`, and `media.rs` (with unit tests and clean fallback to software decode on failure).
* [ ] **M3 Exit Criteria:** Live 720p60 GeForce NOW stream verified on Trimui Smart Pro S (`Dragon's Dogma 2`, `Allwinner CedarX 1280x720 h264`, zero-copy `EGLImage` on `libmali.so.0.32.0`, `~89 MB` `opennow-handheld` RSS / `590 MB` free RAM, `~13.7%` total CPU across 8 cores, `40` steady `dmabuf` FDs dropping cleanly to `4` on teardown, user-confirmed smooth playback); 30+ min continuous soak remaining.

### M4 — Trimui UX, Input, Audio, Wi-Fi & 1 GB RAM Polish
* [x] Ignore `.DS_Store` (and `build-*/`) in `.gitignore`.
* [x] Verify/tune Trimui Smart Pro S controller mapping (`gamecontrollerdb.txt`, Select, Start, Menu (`guide` → Session Menu), and A/B/X/Y verified on device via `sdl.rs` mapped-pad filtering & `app.rs` `guide` (`button == 5`) binding; analog triggers and `xboxLayout` toggle wired cleanly via SDL `GameController`).
* [ ] Verify audio latency on ALSA / PipeWire and ensure clean playback on device hardware.
* [x] Implemented landscape NV12 KMS direct scanout + non-rotated connector guard in `drm_scanout.rs` (`feat/drm-direct-scanout`, requires `crtc_width == window_width && crtc_height == window_height` and `rotate == 0` so both R36S portrait panels and TG5050 Stock `rotate=1` stay on GLES without RGA, with `OPENNOW_DRM_SCANOUT=1/0` override and `DIRECT_HELD_FRAMES = 2`) plus GLES skip gating in `opennow-handheld`; deployed to `10.0.0.29`.
* [ ] Add optional Wi-Fi power-save disable during streams (`iw dev wlan0 set power_save off` with marker file + guaranteed restore on exit/crash) and note Bluetooth 5 GHz coexistence.
* [ ] Verify battery icon readout (`/sys/class/power_supply`) and artwork cache memory budget under 1 GB RAM.

#### Battery & Power Optimization Roadmap
Baseline idle/home telemetry on `10.0.0.29` (`54.9°C` CPU temp even at `52/255` backlight) identified DDR locked at `1200 MHz` `performance`, `com.trimui.cpusave.sh 0` pinning `policy0` min frequency at `1032 MHz`, `ondemand` boosting `policy4` to `1.68–2.16 GHz`, and continuous 60 FPS UI redraws:
* [x] **Tier 1 — Reversible Streaming Power Profile in Stock `launch.sh` (`scripts/deploy.sh`):** Implemented & deployed (`bd22c0f5`, tightened in `803519a7`, toggle `OPENNOW_POWER_PROFILE=1` default) — pauses `com.trimui.cpusave.sh` (`SIGSTOP`/`SIGCONT`), switches `policy0` (`408–936 MHz`, `900 mV` floor) and `policy4` (`408–1008 MHz`, `900 mV` floor) to `schedutil` (enabling kernel EAS), caps `3120000.dmcfreq` to `480–800 MHz` under `sunxi_actmon`, caps `1800000.gpu` at `300 MHz`, and supports `OPENNOW_LED_OFF=1` with an idempotent `EXIT`/`INT`/`TERM`/`HUP` `trap` restoring all original state; pending 60 fps stability & thermal/battery verification with the tightened caps.
* [ ] **Tier 2 — OpenNOW Render-Loop & Wakeup Optimizations (optional for 60 fps users):** Redundant GLES redraws/swaps during active Tier 3 overlay scanout are already skipped (`feat/drm-direct-scanout`). Remaining Tier 2 items (idle Home/Settings UI throttling, 30 fps frame-skipping, and wakeup/sleep audit in `nvst.rs`/`audio.rs`/`cedarc.rs`) are optional for 60 fps streaming.
* [ ] **Tier 3 — Hardware Display Engine Direct Scanout (`feat/drm-direct-scanout`, blocked/impractical on TG5050 Stock `rotate=1`):** Implemented (`99679e18`, `1b27c9e2`, `35bee081`, `44849727`) and live-tested on `10.0.0.29` — `sunxi-drm` Plane `101` hit 60 fps and idled Mali-G57 at `150 MHz`, but `card0-DSI-1/rotate=1` produced a rotated image with pitch-mismatch scanlines on NV12 overlays. `drm_scanout.rs` now auto-guards connected `rotate != 0` connectors (`44849727`) so TG5050 Stock stays cleanly on zero-copy Mali-G57 `EGLImage` (with `OPENNOW_DRM_SCANOUT=1` for testing, while native non-rotated landscape KMSDRM devices still use Tier 3).

### M5 — Packaging, Release & Upstream Sync
* [ ] Produce reproducible release zip for KNULLI (PortMaster) and/or Stock (`Apps/OpenNOW/`), including third-party license collection (`scripts/collect_licenses.py`).
* [ ] Update `README.md` with Trimui installation/build steps and follow the upstream PR plan in [pr-plan.md](pr-plan.md).

---

## 5. Key Risks & Mitigations

| Risk | Impact | Mitigation |
| --- | --- | --- |
| Homebrew `rustc` precedes `rustup` in `PATH` | `cargo` fails to find `aarch64-unknown-linux-gnu` target | **Resolved:** `build.sh` prepends `$HOME/.cargo/bin` to `PATH` |
| `sdl2-sys` CMake picks up Homebrew macOS X11 headers | `cargo zigbuild` fails on macOS with `XGenericEventCookie` redefinition | **Resolved:** `build.sh` isolates `PKG_CONFIG_LIBDIR` & `SDL2_TOOLCHAIN` on `Darwin` |
| `linux_software_fallback` vs embedded GLES window | Software MVP fails or conflicts with handheld GLES window | **Resolved:** `spawn_embedded_openh264` wired in `media.rs` feeding `gles.rs` |
| Missing `libopus.so.0` on Trimui firmware | Audio fails to load at runtime | **Resolved (Stock OS):** `/usr/lib/libopus.so.0.8.0` is present on Stock OS, and `spawn_embedded_openh264` also links vendored static `audiopus_sys` |
| Empty `/etc/ssl/certs` on Stock OS Buildroot | NVST RTSPS handshake fails (`no native root CA certificates found`) | **Resolved:** Enabled `rustls-tls-webpki-roots` alongside `rustls-tls-native-roots` in `opennow-streamer/Cargo.toml` |
| Stock OS Xbox 360 GUID (`TRIMUI Player1`) without PortMaster db | A/B and X/Y face buttons inverted relative to Nintendo-printed labels | **Resolved (Stock `launch.sh`):** `scripts/deploy.sh --stock` exports Nintendo-labeled `SDL_GAMECONTROLLERCONFIG` for `0300a3845e0400008e02000014010000` (`a:b1,b:b0,x:b3,y:b2`) |
| `drm_scanout.rs` Rockchip RGA & `sunxi-drm` `rotate=1` assumptions | Broken/rotated/scanlined overlay if RGA or kernel-rotated NV12 triggers | **Resolved:** `can_use_direct_scanout` requires `crtc_width == window_width && crtc_height == window_height` (portrait R36S stays on GLES), `connected_kernel_rotation_in` keeps `rotate != 0` connectors (TG5050 Stock `card0-DSI-1`) on GLES, `overlay_plane` requires `Overlay` type, `format_modifier != 0` falls back to GLES, and `OPENNOW_DRM_SCANOUT=1/0` overrides |
| A523 `libvdecoder.so` ABI / `nBufFd` uncertainty | Stage 2 crashes or lacks `DMA-BUF` fd export | **Resolved:** Verified on A523 via `tools/cedar-probe --decode` (`sun55iw3p1` offsets exact, `nBufFd` & `get_fd_by_vir` valid NV12 DMA-BUFs at `uv_off=921600`) |
| CedarC `SemTimedWait` polling & SBM 1-frame delay | +10–36 ms decode latency and extra CPU load | **Resolved:** Interposed `SemTimedWait` via `libopennow_streamer_ffi.so` (`RTLD_GLOBAL`) + Miracast/IPTV config (`commonConfigFlag=1`, `eCtlIptvMode=2`, `holding=0`), cutting paced 720p60 E2E from `51.0 ms` (`lag=2..3`) to `7.9 ms` (`lag=0`) |
| Wi-Fi power-save stalls | Periodic 100–1500 ms ping spikes in stream | Disable `power_save` during active stream with guaranteed restore on exit (M4) |
| 1 GB RAM ceiling | OOM kill under high-res artwork + decode buffers | Cap decode queues (`decoded_queue_depth`), keep 720p stream profile, monitor RSS |
