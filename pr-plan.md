# Upstream PR Plan (`OpenCloudGaming/OpenNOW-4Handhelds`)

This document tracks how work in `opennow-trimui` maps cleanly back to upstream pull requests against [`OpenCloudGaming/OpenNOW-4Handhelds`](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds) (`upstream/main`, currently `4d313d2`).

---

## 1. Upstream Target & Local-Only Exclusions

* **Upstream base:** `upstream/main` (`4d313d2`)
* **Local-only files (never cherry-pick into upstream PRs):**
  * `AGENTS.md`
  * `plan.md`
  * `pr-plan.md`
  * `docs/device-tg5050.md` (to be added in M1 on-device recon)
  * `scripts/probe-tg5050.sh`
  * `tools/cedar-probe/`
* **Local-only commits:**
  * `134ff76` — `docs: add Trimui Smart Pro S porting plan and agent guidelines`
  * `8f70770` — `docs: add upstream PR plan for OpenNOW-4Handhelds`
  * `c00b950` — `docs: update plan.md progress and track macOS SDL2 fix in pr-plan.md`
  * `8075f8f` — `chore(tools): add TG5050 SSH probe script and standalone cedar-probe`

---

## 2. PR 1 — `feat/trimui-smart-pro-s`

**Proposed PR title:** `feat: add Trimui Smart Pro S (16:9 / 720p) target, display-aware defaults, and OpenH264 fallback`

### Commits Ready on `origin/main`

| Commit | Message | Scope & Key Files |
| --- | --- | --- |
| `c114adc` | `feat(handheld): infer default resolution and aspect ratio from display` | `opennow-handheld/src/settings.rs`, `app.rs`, `main.rs` — infer default `aspectRatio` & GeForce NOW resolution from detected `window.width × window.height` (keeping 4:3 defaults on `640×480` panels and selecting `1280x720` / `16:9` on `1280×720` panels); add display size to `render_choices()`; remove hardcoded `profile.vsync = true;` override; change desktop `--window` default to `1280×720` (with `--size WxH`); 6 unit tests. |
| `2c84c1d` | `feat(streamer): enable bundled OpenH264 software fallback for embedded Linux` | `opennow-streamer/crates/opennow-streamer-platform/src/linux_backend.rs`, `media.rs` — wire `MediaSession::spawn_embedded_openh264` for H.264 8-bit 4:2:0 SDR when no hardware decoder is available (and hardware was not explicitly forced), plus explicit `"openh264"` backend selection & unit tests. |
| `ee68a33` | `build: add Trimui Smart Pro S target, additive launcher, and deploy script` | `build.sh`, `opennow-handheld/OpenNOW.sh`, `opennow-handheld/stream.trimui.json`, `scripts/collect_licenses.py`, `scripts/deploy.sh`, `.gitignore` — add `./build.sh trimui` (preserving `./build.sh` R36S default), macOS `cargo-zigbuild` CMake/pkg-config isolation, `--no-bundled-licenses`, additive KNULLI/Stock PortMaster + `/dev/cedar_dev` + `/dev/dma_heap/*` + `/usr/trimui/lib` launcher paths, and SSH/rsync deploy script. |
| `6f80584` | `fix(handheld): fall back to desktop OpenGL 2.1 and discover macOS SDL2` | `opennow-handheld/src/sdl.rs` — add macOS `libSDL2` dylib discovery and pre-window desktop OpenGL 2.1 (`GL_CONTEXT_PROFILE_COMPATIBILITY`) fallback when OpenGL ES window creation is unavailable. |
| *(uncommitted)* | `fix(streamer): enable rustls-tls-webpki-roots fallback for NVST RTSPS` | `opennow-streamer/Cargo.toml`, `Cargo.lock` — add `rustls-tls-webpki-roots` alongside `rustls-tls-native-roots` on `tungstenite` so NVST RTSPS succeeds on embedded Linux targets with empty `/etc/ssl/certs`. |
| *(uncommitted)* | `chore(deploy): support Stock OS tar-over-SSH, MainUI launch.sh, and Trimui gamepad mapping` | `scripts/deploy.sh` — Stock OS `/mnt/UDISK/Apps/OpenNOW`, Dropbear `tar`-over-SSH fallback, and Nintendo-labeled `SDL_GAMECONTROLLERCONFIG` for `TRIMUI Player1`. |

> **Pre-PR Decision:** Before submitting PR 1 upstream, decide whether `scripts/deploy.sh` should stay in `opennow-trimui` only (omit or drop in the PR branch) or be included upstream as a generic Trimui/SSH helper. Also verify whether `AGENTS.md` / `plan.md` / `pr-plan.md` remain excluded from the cherry-pick branch.

### Assemble PR 1 Branch

```bash
git fetch upstream
git checkout -b feat/trimui-smart-pro-s upstream/main
git cherry-pick c114adc 2c84c1d ee68a33 6f80584
```

### R36S / RK3326 Non-Regression Guarantees

* `./build.sh` (no args) still produces `build/` with `glibc 2.36`, Rockchip MPP/VPU `.so` blobs, `rockchip-mpp` licenses, and `1024x768` / `4:3` `stream.json`.
* `640×480` panels still infer `4:3` and `1024x768` from GeForce NOW's entitled resolution list.
* `OpenNOW.sh` preserves all existing dArkOS PortMaster branches and `/dev/vpu_service` handling; KNULLI/Stock/Allwinner checks are purely additive.

### PR 1 Pre-Submission Checklist

- [x] `opennow-handheld` host unit tests pass (`11 passed`)
- [x] `opennow-streamer-platform` host unit tests pass (`130 passed; 3 ignored`)
- [x] `cargo zigbuild --tests -p opennow-streamer-platform` compiles Linux tests cleanly
- [x] `./build.sh trimui` and `./build.sh` (R36S) both cross-compile cleanly
- [x] Local macOS `1280×720` (16:9) & `640×480` (4:3) desktop smoke tests pass (`opennow-handheld` + `opennow-core`)
- [x] M1 on-device SSH recon ([docs/device-tg5050.md](docs/device-tg5050.md)): confirmed Stock OS `glibc 2.33` (`OPENNOW_GLIBC=2.31` in `build.sh` is binary-compatible; optionally bump to `2.33` if targeting Stock OS only)
- [x] M2 on-device smoke test on Trimui Smart Pro S: `1280×720` fullscreen UI, auth & 139-game library, live 720p60 OpenH264 software stream (`Dragon's Dogma 2`, `~142 MB` total RSS), and `TRIMUI Player1` A/B/X/Y mapping (`Select + X` opens Session Menu; binding SDL `guide` / `MENU` deferred to M4)
- [ ] Rebase/cherry-pick onto latest `upstream/main` and verify clean diff without local-only docs

---

## 3. PR 2 — `feat/allwinner-cedarc-decoder`

**Proposed PR title:** `feat(linux-video): add Allwinner CedarX (libcedarc) hardware decoder backend`

### Planned Scope (M3–M4)

* **`opennow-streamer-platform-linux/src/video/cedarc.rs`** (additive module alongside `video/mpp.rs`):
  * Dynamically load `libvdecoder.so` / `libvideoengine.so` via `libloading` (`RTLD_GLOBAL`) + `AddVDPluginSingle`.
  * Implement `VideoDecoder` outputting `DecodedVideoFrame::DmaBuf` (`NV12` / `nBufFd`) directly into `frame_producer/gles.rs` (`EGL_EXT_image_dma_buf_import` → `GL_TEXTURE_EXTERNAL_OES`).
  * Apply A523-verified mitigations if needed from M3 `tools/cedar-probe` (e.g., thin C shim for `SemTimedWait` interpose and/or SBM PPS-suffix flush).
* **Backend selection & capability probing** (`session.rs`, `capability.rs`, `video/mod.rs`):
  * Add `DecoderBackend::CedarC` and `DecoderPreference::CedarCOnly`, probed ahead of `Mpp` / `V4l2` with clean fallback to software decode on failure.
* **Scanout & non-Rockchip guard** (`drm_scanout.rs` / M4):
  * Ensure Rockchip RGA / portrait-panel scanout paths stay disabled on non-Rockchip hardware so Mali-G57 remains on the GLES presentation path.
* **Optional M4 polish** (either part of PR 2 or a small follow-up PR if cleaner):
  * Trimui controller / `MENU` button handling and Wi-Fi `power_save` restoration if generalized cleanly.

### PR 2 Pre-Submission Checklist

- [ ] `tools/cedar-probe` validates A523 `libvdecoder.so` struct ABI (`_Static_assert`), `nBufFd` export, and latency
- [ ] Sustained 720p60 16:9 GeForce NOW stream on Trimui Smart Pro S (30+ min, CPU < 20%, RSS < 200 MB, zero DMA-BUF fd leaks)
- [ ] Software fallback still works cleanly when `libvdecoder.so` or `/dev/cedar_dev` is absent
- [ ] R36S (`./build.sh` + Rockchip MPP) remains completely unaffected

---

## 4. Upstream Sync & Maintenance Workflow

When `OpenCloudGaming/OpenNOW-4Handhelds` advances or new upstreamable commits land on `opennow-trimui`:

1. Fetch upstream:
   ```bash
   git fetch upstream
   ```
2. Update `main` in `opennow-trimui` (merge or rebase carefully, keeping local docs separate) and record any new upstreamable commit hashes in the PR 1 / PR 2 tables above.
3. Keep `tools/cedar-probe` either in a separate commit (or local-only if not meant for upstream) so `feat/allwinner-cedarc-decoder` stays focused on production code.
