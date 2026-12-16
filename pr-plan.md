# Upstream PR Plan (`OpenCloudGaming/OpenNOW-4Handhelds`)

This document tracks how work in [`dasannikov/OpenNOW-4Handhelds`](https://github.com/dasannikov/OpenNOW-4Handhelds) maps cleanly back to upstream pull requests against [`OpenCloudGaming/OpenNOW-4Handhelds`](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds) (`upstream/main`, currently `4d313d2`), as well as selective backports from [`OpenCloudGaming/OpenNOW`](https://github.com/OpenCloudGaming/OpenNOW) (`opennow/main`).

---

## 1. Upstream Target & Local-Only Exclusions

* **Upstream base:** `upstream/main` (`4d313d2`) — mirrored directly on local `main` (never commit directly to `main`).
* **Local-only files (kept on `dev` only, never merged into PR branches):**
  * `AGENTS.md`
  * `plan.md`
  * `pr-plan.md`
  * `docs/device-tg5050.md`
  * `scripts/deploy.sh`
  * `scripts/probe-tg5050.sh`
  * `tools/cedar-probe/`
* **Local-only commits on `dev` (ahead of `feat/allwinner-cedarc`):**
  * `aa67779b` — `chore(tools): add TG5050 deploy script, SSH probe, and standalone cedar-probe`
  * `c0b1b002` — `docs: add Trimui Smart Pro S porting plans, device recon, and agent guidelines`
  * `0e50d92b` — `docs: update pr-plan.md and AGENTS.md for fork and branch workflow`
  * `94d213c8` — `chore(tools): add H.264 decode and ABI check to cedar-probe`
  * `f5b01df0` — `docs: hold PR 1 until M3 and track CedarX implementation in plan.md and pr-plan.md`
  * `ca53a44a` — `chore(tools): add 60fps pacing, miracast/PPS flush, and SemTimedWait interpose to cedar-probe`
  * `3c1de7b8` — `docs: record A523 cedar-probe 720p60 benchmarks and update PR 2 commits`
  * `ce3f3091` — `chore(deploy): unlink existing binaries before tar extract to avoid ETXTBSY`
  * `da390901` — `docs: update plan.md and pr-plan.md for Select/Start/Menu fix and live CedarX telemetry`
  * `dabe189d` — `docs: mark Trimui Select/Start/Menu button fix verified on device`
  * `8f88f012` — `docs: add battery and power optimization roadmap to plan.md`
  * `bd22c0f5` — `chore(deploy): add reversible streaming power profile to Stock launch.sh`
  * `c1f6bccb` — `docs: mark Tier 1 streaming power profile deployed in plan.md`

---

## 2. PR 1 — `feat/trimui-smart-pro-s` (**Opened:** [#4](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds/pull/4))

**PR title:** `feat: add Trimui Smart Pro S (16:9 / 720p) target, display-aware defaults, OpenH264 fallback, and mapped gamepad fixes`

> **Status:** Opened at [`OpenCloudGaming/OpenNOW-4Handhelds#4`](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds/pull/4), cross-linked to stacked hardware decode PR [`#5`](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds/pull/5).

### Commits Ready on `feat/trimui-smart-pro-s`

| Commit | Message | Scope & Key Files |
| --- | --- | --- |
| `b74109a7` | `feat(handheld): infer default resolution and aspect ratio from display` | `opennow-handheld/src/settings.rs`, `app.rs`, `main.rs` — infer default `aspectRatio` & GeForce NOW resolution from detected `window.width × window.height` (keeping 4:3 defaults on `640×480` panels and selecting `1280x720` / `16:9` on `1280×720` panels); add display size to `render_choices()`; remove hardcoded `profile.vsync = true;` override; change desktop `--window` default to `1280×720` (with `--size WxH`); 6 unit tests. |
| `10e5f6eb` | `feat(streamer): enable bundled OpenH264 software fallback for embedded Linux` | `opennow-streamer/crates/opennow-streamer-platform/src/linux_backend.rs`, `media.rs` — wire `MediaSession::spawn_embedded_openh264` for H.264 8-bit 4:2:0 SDR when no hardware decoder is available (and hardware was not explicitly forced), plus explicit `"openh264"` backend selection & unit tests. |
| `6641d294` | `build: add Trimui Smart Pro S target and additive launcher` | `.gitignore`, `build.sh`, `opennow-handheld/OpenNOW.sh`, `opennow-handheld/stream.trimui.json`, `scripts/collect_licenses.py` — add `./build.sh trimui` (preserving `./build.sh` R36S default), macOS `cargo-zigbuild` CMake/pkg-config isolation, `--no-bundled-licenses`, and additive KNULLI/Stock PortMaster + `/dev/cedar_dev` + `/dev/dma_heap/*` + `/usr/trimui/lib` launcher paths. |
| `c894994b` | `fix(handheld): fall back to desktop OpenGL 2.1 and discover macOS SDL2` | `opennow-handheld/src/sdl.rs` — add macOS `libSDL2` dylib discovery and pre-window desktop OpenGL 2.1 (`GL_CONTEXT_PROFILE_COMPATIBILITY`) fallback when OpenGL ES window creation is unavailable. |
| `cec717d9` | `fix(streamer): enable rustls-tls-webpki-roots fallback for NVST RTSPS` | `opennow-streamer/Cargo.toml`, `Cargo.lock` — add `rustls-tls-webpki-roots` alongside `rustls-tls-native-roots` on `tungstenite` so NVST RTSPS succeeds on embedded Linux targets with empty `/etc/ssl/certs`. |
| `da94b90f` | `fix(handheld): preserve mapped Select/Start buttons and bind Guide/Menu to session overlay` | `opennow-handheld/src/sdl.rs`, `app.rs` — inspect `SDL_GameControllerMapping` bindings (`MappedButtons` + `bound_mask`), stop dropping controller `back`/`start` (`4`/`6`) on mapped pads or non-RK3326 pads (`<= 16` buttons), bind SDL `guide` (`button == 5`) alongside R36S FN (`button == 16`) for the Session Menu, and add 6 unit tests. |
| `f0a69157` | `fix(handheld): derive missing aspect ratio from saved resolution` | `opennow-handheld/src/settings.rs` — CodeRabbit review on #4: a missing/empty `aspectRatio` is derived from the valid saved `resolution` before falling back to the display aspect (e.g. `1280x720` on a `640×480` panel stays `16:9`); 1 unit test. |
| `9d06d6f1` | `fix(streamer): honor audio device and join workers in openh264 startup` | `opennow-streamer-platform/src/media.rs`, `opennow-streamer-platform-linux/src/audio.rs` — CodeRabbit review on #4: pass the selected audio output to bundled playback via additive `Speaker::open_device()` (`Speaker::open()` unchanged), and close queues + join started workers when the audio/speaker thread fails to spawn. |
| `f3cf4d8f` | `fix(streamer): convert openh264 frames with signaled range and matrix` | `opennow-streamer-platform/src/h264.rs`, `media.rs` — CodeRabbit review on #4: parse SPS VUI `video_full_range_flag` / `matrix_coefficients`, normalize limited range before the matrix (default limited BT.709 when unsignaled), and report the matrix used in the RGBA frame descriptor; 3 unit tests. |

> **Note:** Personal SSH deploy tooling (`scripts/deploy.sh`, including Stock OS `tar`-over-SSH and `TRIMUI Player1` `SDL_GAMECONTROLLERCONFIG`) is intentionally kept local-only on `dev` (`aa67779b`, `ce3f3091`) rather than on `feat/trimui-smart-pro-s`.

### PR 1 Branch Status & Sync

`feat/trimui-smart-pro-s` is already branched cleanly off `main` (`4d313d2`) with zero local-only files. To update it when `upstream/main` advances:

```bash
git fetch upstream
git checkout main && git merge --ff-only upstream/main
git checkout feat/trimui-smart-pro-s && git rebase main
```

### R36S / RK3326 Non-Regression Guarantees

* `./build.sh` (no args) still produces `build/` with `glibc 2.36`, Rockchip MPP/VPU `.so` blobs, `rockchip-mpp` licenses, and `1024x768` / `4:3` `stream.json`.
* `640×480` panels still infer `4:3` and `1024x768` from GeForce NOW's entitled resolution list.
* `OpenNOW.sh` preserves all existing dArkOS PortMaster branches and `/dev/vpu_service` handling; KNULLI/Stock/Allwinner checks are purely additive.

### PR 1 Pre-Submission Checklist

- [x] `opennow-handheld` host unit tests pass (`16 passed`)
- [x] `opennow-streamer-platform` host unit tests pass (`130 passed; 3 ignored`)
- [x] `cargo zigbuild --tests -p opennow-streamer-platform` compiles Linux tests cleanly
- [x] `./build.sh trimui` and `./build.sh` (R36S) both cross-compile cleanly
- [x] Local macOS `1280×720` (16:9) & `640×480` (4:3) desktop smoke tests pass (`opennow-handheld` + `opennow-core`)
- [x] M1 on-device SSH recon ([docs/device-tg5050.md](docs/device-tg5050.md)): confirmed Stock OS `glibc 2.33` (`OPENNOW_GLIBC=2.31` in `build.sh` is binary-compatible; optionally bump to `2.33` if targeting Stock OS only)
- [x] M2 on-device smoke test on Trimui Smart Pro S: `1280×720` fullscreen UI, auth & 139-game library, live 720p60 OpenH264 software stream (`Dragon's Dogma 2`, `~142 MB` total RSS), and `TRIMUI Player1` A/B/X/Y mapping (Select/Start, SDL `guide`/`MENU`, and A/B/X/Y all verified on device in `da94b90f`)
- [x] Assemble clean `feat/trimui-smart-pro-s` branch off `upstream/main` (`4d313d2`) without local-only docs/tools (re-verify diff when submitting PR)
- [x] Address CodeRabbit review on #4 (`f0a69157`, `9d06d6f1`, `f3cf4d8f`): host tests pass (`opennow-handheld` settings `7 passed`, `opennow-streamer-platform` `132 passed; 3 ignored`) and `cargo zigbuild --tests -p opennow-streamer-platform` compiles for Linux
- [ ] Re-verify OpenH264 colors (black level / saturation) on the Trimui Smart Pro S after `f3cf4d8f`, (`feat/trimui-smart-pro-s` pushed at `f3cf4d8f`; `feat/allwinner-cedarc` rebased onto it as `c8356a7b`, `d0f54d41` and force-pushed)

---

## 3. PR 2 — `feat/allwinner-cedarc` (**Opened:** [#5](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds/pull/5))

**PR title:** `feat(linux-video): add Allwinner CedarX (libcedarc) hardware decoder backend`

> **Status:** Opened at [`OpenCloudGaming/OpenNOW-4Handhelds#5`](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds/pull/5) (stacked on [`#4`](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds/pull/4); ready for on-device photo/screenshot attachment).

### Commits Ready on `feat/allwinner-cedarc` (stacked on `feat/trimui-smart-pro-s`)

| Commit | Message | Scope & Key Files |
| --- | --- | --- |
| `c8356a7b` | `feat(linux-video): add Allwinner CedarX (libcedarc) hardware decoder backend` | `opennow-streamer/crates/opennow-streamer-platform-linux/src/video/{cedarc_ffi,cedarc,mod}.rs`, `capability.rs`, `session.rs`, `opennow-streamer/crates/opennow-streamer-platform/src/{linux_backend,media}.rs` — `sun55iw3p1` CedarC FFI + layout tests, dynamic `dlopen(..., RTLD_GLOBAL)` loader, zero-copy `DmaBufFrame` (`nBufFd` / `get_fd_by_vir`) + CPU NV12 fallback, `DecoderBackend::CedarC` / `DecoderPreference::CedarCOnly`, and unit tests preserving Rockchip MPP & OpenH264 fallback. |
| `d0f54d41` | `fix(cedarc): fix VDECODE_RESULT_OK loop, load H264/H265 plugins directly, and add SemTimedWait SBM wake` | `video/cedarc.rs`, `video/mod.rs`, `platform-linux/src/lib.rs`, `platform/src/lib.rs`, `ffi/src/lib.rs`, `opennow-handheld/src/stream.rs` — `AddVDPluginSingle` for `libawh264.so`/`libawh265.so`, `VDECODE_RESULT_OK` loop fix, Miracast/IPTV 0-lag config (`common_config_flag=1`, `e_ctl_iptv_mode=2`, `holding=0`), and `SemTimedWait` futex-wake interpose (`RTLD_GLOBAL`). |

### Remaining M3–M4 Work

* **Live 720p60 GeForce NOW stream soak** on Trimui Smart Pro S (initial live check confirmed `Allwinner CedarX 1280x720 h264` zero-copy `EGLImage` on Mali-G57, `~89 MB` `opennow-handheld` RSS, `~13.7%` total CPU, steady `40` `dmabuf` FDs dropping cleanly to `4` on teardown; 30+ minute soak remaining).
* **Scanout & non-Rockchip guard** (`drm_scanout.rs` / M4): ensure Rockchip RGA / portrait-panel scanout paths stay disabled on non-Rockchip hardware so Mali-G57 remains on the GLES presentation path.
* **Optional M4 polish** (either part of PR 2 or a small follow-up PR if cleaner): Trimui analog triggers and Wi-Fi `power_save` restoration if generalized cleanly.

### PR 2 Pre-Submission Checklist

- [x] `cedarc_ffi.rs` + `cedarc.rs` implemented and wired across `opennow-streamer-platform-linux`, `opennow-streamer-platform`, `opennow-streamer-ffi`, and `opennow-handheld` (`c8356a7b`, `d0f54d41`)
- [x] `opennow-streamer-platform` (`130 passed; 3 ignored`) and `opennow-handheld` (`16 passed`) host tests and `cargo zigbuild --tests` (`aarch64-unknown-linux-gnu.2.31`) compile cleanly
- [x] `./build.sh trimui` and `./build.sh` (R36S) cross-compile cleanly
- [x] `tools/cedar-probe --decode` validated A523 `libvdecoder.so` struct ABI (`_Static_assert`), `nBufFd` / `get_fd_by_vir` NV12 DMA-BUF export (`uv_off=921600`), `367.1 fps` unpaced 720p throughput, and `7.9 ms` (`lag=0`) paced 60 fps latency with `SemTimedWait` + Miracast/IPTV config
- [x] Initial live 720p60 16:9 GeForce NOW stream verified on Trimui Smart Pro S (`~89 MB` RSS, `~13.7%` CPU, steady `40` `dmabuf` FDs with zero teardown leak, user-confirmed smooth playback)
- [ ] Sustained 30+ min continuous soak on Trimui Smart Pro S (and software fallback verification when `libvdecoder.so` or `/dev/cedar_dev` is absent)
- [ ] R36S (`./build.sh` + Rockchip MPP) remains completely unaffected

---

## 4. PR 3 — `backport/opennow-1.0.7` (**Opened:** [#6](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds/pull/6))

**PR title:** `fix: backport high-value streaming, audio, and discovery fixes from OpenNOW v1.0.7`

> **Status:** Opened at [`OpenCloudGaming/OpenNOW-4Handhelds#6`](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds/pull/6) (standalone, non-stacking off `main` `4d313d2` — independent of `#4` and `#5`, and merged into `dev` at `09b1aae9`).

### Commits on `backport/opennow-1.0.7` (touching `opennow-core/` & `opennow-streamer/` only)

| Commit | Upstream | Message & Scope |
| --- | --- | --- |
| `bf4f1b72` | `#1451` | `fix(streamer): leave room for repaired gap frames in media queues` — bump `ENCODED_MEDIA_QUEUE_CAPACITY` (8→32) and Linux `encoded_queue_depth` (16→32). |
| `c2002a25` | `#1450` | `fix(streamer): run NVST FEC gap waits in parallel` — multi-gap `PendingNackRange` tracking + `poll_recovery` in `nvst.rs` and `nvst_recovery_tests.rs`. |
| `fe2b2342` | `#1170`+`#1192`+`#1481` | `feat(streamer): add bounded NVST audio jitter buffer and playout recovery` — receive-side `AudioJitterBuffer` without mic RED / `str0m` rewrite. |
| `25342ef3` | `#1470` | `fix(linux-video): improve decoder backlog drop and keyframe recovery gating` — generic Linux queue overflow & keyframe recovery gating (`queue.rs`, `session.rs`, `media.rs`). |
| `f5497100` | `#1498` | `fix(linux-video): wake embedded Linux video publisher on output` — coalescing `SyncSender<()>` wakeup mailbox replacing 2 ms polling loop. |
| `b7e72219` | `#1207`+`#1251`+`#1454`+`#1515` | `fix(linux-audio): recover after sustained output stalls and cap pw-cat backlog` — bounded ALSA/PipeWire writes, `pw-cat` backlog cap, cancellable `AudioOutput::reopen`. |
| `95cf94e5` | `#1480` | `fix(core,streamer): use browser identity for NVIDIA WebRTC seats` — non-Windows `apply_session_client_identity` for NVIDIA WebRTC CREATE/RESUME while preserving Alliance headers. |
| `8b175c69` | `#1512` | `fix(core): retry transient regional discovery for existing seats` — `DiscoveryRetry` + `Cancellation::sleep` across `requests.rs`, `cloudmatch.rs`, `gfn.rs`, `routing_tests.rs`. |
| `6340ee82` | review | `fix(linux-audio): use nonblocking alsa writes and bound suspend recovery` — CodeRabbit review on #6: `SND_PCM_NONBLOCK` so the 250 ms deadline and cancellation bound ALSA writes; `ESTRPIPE` resumes/prepares within the deadline or reports a stall for the bounded reopen instead of disabling a fixed `alsa:` output (matches upstream's nonblocking open; suspend handling goes beyond upstream). |
| `08cb62ed` | review | `fix(linux-video): reject deltas at submit after a stale backlog drop` — CodeRabbit review on #6: share the submit-side `video_needs_keyframe` flag with the worker so stale-backlog recovery rejects deltas as `DroppedOldest` and the media-layer keyframe retry runs. |
| `872d495e` | review | `fix(streamer): ignore late audio from a superseded ssrc` — CodeRabbit review on #6: retired SSRCs cannot reset the jitter buffer's queue/target while the current source is active (1 s idle handover). |
| `5b915422` | review | `fix(linux-audio): pace speaker playback when pipewire trims pcm` — CodeRabbit review on #6: `Speaker::write` waits out a `Trimmed` chunk in real time instead of letting the bundled-decoder worker spin. |
| `b6485d69` | review | `fix(streamer): release red carriers when the recovered packet is due` — CodeRabbit review on #6: release a RED carrier at the deadline of the oldest packet it recovers (from RED header offsets, mirroring `depacketize`). |

### PR 3 Checklist

- [x] `backport/opennow-1.0.7` branched cleanly off `upstream/main` (`4d313d2`) with only `opennow-core/` and `opennow-streamer/` touched
- [x] `opennow-core` (`--no-default-features`), `opennow-streamer-core`, `opennow-streamer-platform`, and `opennow-streamer-transport` (`nvst_audio`, `recovery_tests`, `fec_`) host unit tests pass
- [x] `cargo zigbuild --tests -p opennow-streamer-platform-linux -p opennow-streamer-platform` (`aarch64-unknown-linux-gnu.2.36` on `backport/opennow-1.0.7` and `.2.31` on `dev` with CedarX) compiles Linux tests cleanly
- [x] `./build.sh` (R36S) and `./build.sh trimui` cross-compile cleanly on both `backport/opennow-1.0.7` and `dev`
- [x] Trimui Smart Pro S on-device smoke test passes
- [x] Pushed `backport/opennow-1.0.7` to `origin` (`dasannikov/OpenNOW-4Handhelds`) and opened standalone PR [`#6`](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds/pull/6)
- [x] Address CodeRabbit review on #6 (`6340ee82`, `08cb62ed`, `872d495e`, `5b915422`, `b6485d69`; merged into `dev` at `1ffe2e1f`): `opennow-streamer-platform-linux` tests run in an aarch64 Debian container with the ALSA fixtures (`157 passed`, 1 already failing there: `continuous_opus_rejections_disable_audio_only`) and `opennow-streamer-transport` (`334 passed`, 2 already failing: `input_write_rejection_restores_gamepad_codec_after_partial_batch`, `mjolnir_nack_sender_adapts_to_new_rtt_without_resetting_attempts`)
- [ ] Trimui on-device audio check after the #6 review fixes (ALSA nonblocking output, suspend/resume), then push `backport/opennow-1.0.7`

---

## 4a. PR 4 — `feat/trimui-icons` (**Not opened yet**)

**PR title (draft):** `feat(handheld): rune duotone dock icons and trimui launcher icon`

> **Status:** Local branch off `main` (`4d313d2`), merged into `dev` at `62922680` and `ca72180f`. Not pushed; PR to be opened later.

| Commit | Scope | Description |
| --- | --- | --- |
| `8beb06d4` | asset | `feat(handheld): add trimui stock os launcher icon` — `opennow-handheld/assets/trimui-icon.png` (green cloud on rounded white tile, transparent corners). |
| `76e3ecae` | ui | `feat(handheld): use rune duotone icons for the home dock` — Store/Settings/Exit use Rune Icons duotone `shopping-bag`, `settings-2`, `log-out`, recoloured white + white @ 35% for the `#34383F` dock; Apache-2.0 license bundled as `assets/LICENSE-runeicons.txt`. |
| `08f0b68c` | asset | `fix(handheld): size trimui launcher icon to the stock 300px grid` — 300×300 canvas with the tile at 200×200 and 50 px margins, matching `/usr/trimui/apps/*` icons; squash into `8beb06d4` before opening. |

Local-only follow-up on `dev`: `chore(deploy): install trimui launcher icon for stock os apps` (`scripts/deploy.sh --stock` writes `trimui-icon.png` as `icon.png`, falling back to `opennow-mark.png`).

### PR 4 Checklist

- [x] Branched off `main`; touches only `opennow-handheld/assets/` (no code changes, file names unchanged)
- [x] New SVGs render with `resvg 0.45.1` (the crate's pinned version) on the dock colours
- [ ] On-device check of the dock icons on Trimui (720p) and R36S (480p)
- [ ] Decide whether the PR should also ship stock-OS packaging (`config.json`, `launch.sh`, `icon.png`) from `./build.sh trimui`, so the launcher icon is used upstream
- [ ] Push `feat/trimui-icons` and open the PR

---

## 4b. PR 5 — `feat/drm-direct-scanout` (**Not opened yet**)

**PR title (draft):** `feat(linux): enable landscape NV12 KMS overlay scanout and skip redundant GLES redraws`

> **Status:** Local branch off `main` (`4d313d2`), merged into `dev` (`d4914da5`, `f579863e`, `9298f6b1`) and deployed to `10.0.0.29`. Live Trimui testing showed `sunxi-drm` `rotate=1` produces rotated/scanlined NV12 overlays on Plane `101`, so `44849727` auto-guards `rotate != 0` connectors back to Mali-G57 GLES while preserving Tier 3 for native non-rotated landscape KMSDRM devices.

| Commit | Scope | Description |
| --- | --- | --- |
| `99679e18` | streamer | `feat(linux-video): enable landscape NV12 KMS overlay direct scanout` — `drm_scanout.rs`: `arm_display_scanout` enables NV12 `Overlay` planes when CRTC dimensions match the SDL window (`can_use_direct_scanout`), raises `zpos`, sets standard enum `COLOR_ENCODING`/`COLOR_RANGE` when present, caps held buffers at `DIRECT_HELD_FRAMES = 2`, guards non-linear modifiers, fixes suspend/present mutex race, adds `OPENNOW_DRM_SCANOUT` opt-out and 3 unit tests. |
| `1b27c9e2` | handheld | `perf(handheld): skip GLES redraws while KMS overlay plane is active` — `opennow-handheld/src/{app,main,stream}.rs`: suspend scanout in `NativeStream::drop` and on toast overlays, track `ScanoutPrimaryState` (spinner/last frame until live overlay frame arrives, one primary clear on entry/resume/resize, then skip `painter` & `sdl.swap()` while pacing `frame_interval`), and add 1 unit test. |
| `35bee081` | handheld | `fix(handheld): snapshot scanout sequence after suspending overlay` — `opennow-handheld/src/app.rs`: call `stream.set_scanout_suspended(suspend)` before snapshotting `NativeStream::scanout_sequence()` into `on_suspend` so an in-flight `present_display_plane()` cannot race the resume sequence. |
| `44849727` | streamer | `fix(linux-video): keep kernel-rotated DRM connectors on the GPU GLES path` — `drm_scanout.rs`: detect connected `/sys/class/drm/*/rotate != 0` connectors (`connected_kernel_rotation_in`) and keep them on GLES in `Auto` mode (`OPENNOW_DRM_SCANOUT=1` forces on, `0` forces off); update & add sysfs unit tests. |

### R36S / RK3326 & TG5050 Non-Regression Guarantees

* `can_use_direct_scanout` rejects mismatched CRTC/window dimensions (e.g. R36S `480×640` portrait CRTC behind a `640×480` SDL window), keeping R36S on the GLES path without Rockchip RGA.
* `connected_kernel_rotation_in` keeps connectors using kernel rotation (`rotate != 0`, e.g. TG5050 Stock `card0-DSI-1`) on Mali-G57 GLES cleanly unless `OPENNOW_DRM_SCANOUT=1` is explicitly set.
* `overlay_plane` strictly requires `Overlay` plane type (never falling back to Primary/Cursor planes), and `OPENNOW_DRM_SCANOUT=0` disables direct scanout immediately at runtime.

### PR 5 Checklist

- [x] Branched off `main` (`4d313d2`) with zero local-only files
- [x] `opennow-handheld` host unit tests pass (`18 passed` on `dev`, `6 passed` on `feat/drm-direct-scanout`)
- [x] `opennow-streamer-platform` host unit tests pass (`130 passed; 3 ignored` on `feat/drm-direct-scanout`; `132 passed; 3 ignored` on `dev`)
- [x] `cargo zigbuild --tests` (`aarch64-unknown-linux-gnu.2.36` on branch and `.2.31` on `dev`) compiles cleanly with zero warnings in `drm_scanout.rs`
- [x] `./build.sh trimui` and `./build.sh` (R36S) cross-compile cleanly and deployed to `10.0.0.29`
- [x] Live Trimui hardware test identified `sunxi-drm` `rotate=1` NV12 overlay limitation and verified `44849727` `rotate != 0` guard design
- [ ] Re-verify clean GLES stream on Trimui Smart Pro S after `44849727` (and test Tier 3 on a native non-rotated landscape KMSDRM panel if available) before pushing `feat/drm-direct-scanout`

---

## 5. Branch Layout & Upstream Sync Workflow

### Remotes & Branches

* **`origin`** (`dasannikov/OpenNOW-4Handhelds`) — personal fork of `OpenCloudGaming/OpenNOW-4Handhelds`.
* **`upstream`** (`OpenCloudGaming/OpenNOW-4Handhelds`, push disabled) — direct upstream for handheld changes and PR targets.
* **`opennow`** (`OpenCloudGaming/OpenNOW`, `--no-tags`, push disabled) — read-only parent desktop repo (`native/opennow-core/`, `native/opennow-streamer/`), used to selectively backport core/streamer fixes.

| Branch | Purpose |
| --- | --- |
| `main` | Clean fast-forward mirror of `upstream/main` (`4d313d2`). Never commit directly here. |
| `feat/trimui-smart-pro-s` | PR 1 branch off `main` — upstreamable Trimui 16:9/720p, OpenH264, build/launcher, and TLS fixes. |
| `feat/allwinner-cedarc` | PR 2 branch (M3) — Allwinner CedarX (`libcedarc` / `libvdecoder`) hardware decoder backend. |
| `feat/drm-direct-scanout` | PR 5 branch (Tier 3) — landscape NV12 KMS overlay direct scanout + skip redundant GLES redraws. |
| `backport/opennow-*` | Dedicated branch(es) off `main` for selective path-mapped backports (`native/opennow-*` → `opennow-*`) from `opennow/main`. |
| `dev` | Daily working & integration branch combining feature/backport branches with local-only docs and tools (`AGENTS.md`, `plan.md`, `pr-plan.md`, `docs/device-tg5050.md`, `scripts/deploy.sh`, `scripts/probe-tg5050.sh`, `tools/cedar-probe/`). |

### Syncing Remotes

1. Fetch upstream and parent `OpenNOW`:
   ```bash
   git fetch upstream
   git fetch opennow main
   ```
2. Fast-forward `main` when `upstream/main` advances, then rebase feature/backport branches and merge/rebase `dev`:
   ```bash
   git checkout main && git merge --ff-only upstream/main && git push origin main
   ```
3. To backport fixes from `OpenCloudGaming/OpenNOW`, branch `backport/opennow-<tag>` off `main`, apply path-mapped patches (`native/opennow-core` → `opennow-core`, `native/opennow-streamer` → `opennow-streamer`), verify builds/tests, and integrate into `dev`.
4. Keep `tools/cedar-probe/` and local docs on `dev` so `feat/trimui-smart-pro-s` and `feat/allwinner-cedarc` stay strictly PR-ready.
