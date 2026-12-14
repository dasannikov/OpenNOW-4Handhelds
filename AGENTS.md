# Agent & Development Rules (`opennow-trimui`)

## Scope & Target Device

This repository ports [OpenCloudGaming/OpenNOW-4Handhelds](https://github.com/OpenCloudGaming/OpenNOW-4Handhelds) (GeForce NOW native Rust client, MIT) to the **Trimui Smart Pro S (TG5050)** (`aarch64` Allwinner A523, Mali-G57 MC1, 1 GB RAM, 1280×720, Stock Linux 5.15 / KNULLI).

**Core Principle:** Every code change MUST stay **upstream PR-ready** so Trimui Smart Pro S support can be contributed cleanly back to `OpenCloudGaming/OpenNOW-4Handhelds` without breaking R36S / RK3326 / dArkOS.

---

## Mandatory Upstream PR-Readiness Rules

1. **Preserve R36S / RK3326 / dArkOS Defaults**
   - Never break or regress existing R36S behavior. `./build.sh` with no arguments must continue building the R36S target identically.

2. **Auto-Detect Resolution & Aspect Ratio (No Device-Specific Hardcoding)**
   - In `opennow-handheld/src/settings.rs` and `main.rs`, infer the default stream resolution and aspect ratio from the detected display (`window.width × window.height`) instead of overwriting 4:3 defaults with hardcoded `1280x720` for all handhelds.
   - 4:3 panels (e.g. R36S `640×480`) must keep 4:3 defaults; 16:9 panels (e.g. Trimui Smart Pro S `1280×720`) must automatically pick `1280x720` / `16:9` (preferring an exact or aspect-matched entry over `resolutions.first()`).

3. **Additive Hardware Decoder (`video/cedarc.rs`)**
   - Implement Allwinner CedarX (`libcedarc` / `libvdecoder`) as a separate `DecoderBackend::CedarC` module (`opennow-streamer-platform-linux/src/video/cedarc.rs`) loaded dynamically via `dlopen`, sitting alongside `video/mpp.rs`.
   - Never remove or break Rockchip MPP.
   - Guard Rockchip RGA / portrait-panel scanout paths in `drm_scanout.rs` so non-Rockchip devices stay on the GLES presentation path unless explicitly verified.

4. **Multi-Target Build Script**
   - Keep `./build.sh` defaulting to R36S and add an explicit Trimui target (e.g. `./build.sh trimui` or `--device trimui`) with parameterized `glibc` (`OPENNOW_GLIBC`) and Trimui defaults, omitting Rockchip `.so` blobs (`librockchip_mpp.so.*`, `librockchip_vpu.so.*`) for Trimui builds.

5. **Additive Launcher (`opennow-handheld/OpenNOW.sh`)**
   - Add KNULLI / Trimui PortMaster paths as extra `elif` branches rather than replacing existing dArkOS paths.
   - Check `/dev/cedar_dev` and `/dev/dma_heap` alongside `/dev/vpu_service`.

6. **Branch Workflow & Clean, Atomic, Semantic Commits (PR-Split Friendly)**
   - Never commit directly to `main` (it mirrors `upstream/main`).
   - Develop upstreamable code on feature/backport branches off `main` (`feat/trimui-smart-pro-s`, `feat/allwinner-cedarc`, `backport/opennow-*`), and keep local planning/device-recon docs and tools (`plan.md`, `pr-plan.md`, `AGENTS.md`, `docs/device-tg5050.md`, `scripts/deploy.sh`, `scripts/probe-tg5050.sh`, `tools/cedar-probe/`) on `dev` in **separate commits** so PR branches stay clean.
   - Use semantic commit messages (`feat:`, `fix:`, `build:`, `docs:`, `refactor:`).
   - Structure upstreamable work into focused PRs (tracked in [pr-plan.md](pr-plan.md)):
     - **PR 1 (`feat/trimui-smart-pro-s`):** Display-aware resolution/aspect-ratio selection + multi-device build/launcher support (Trimui & KNULLI).
     - **PR 2 (`feat/allwinner-cedarc`):** Allwinner A523 CedarX (`libcedarc` / `libvdecoder`) hardware decoder backend.

7. **Keep Plans Updated (`plan.md` & `pr-plan.md`)**
   - Proactively update [plan.md](plan.md) (`- [x]` / `- [ ]` checkboxes, host/device status, discoveries, and resolved risks) whenever a milestone task, device target, or workaround is completed — without waiting to be asked.
   - Proactively update [pr-plan.md](pr-plan.md) (PR commit tables, cherry-pick commands, checklists, and local-only exclusions) whenever upstreamable or local-only commits land.
   - Always keep `plan.md`, `pr-plan.md`, and `AGENTS.md` updates in separate `docs:` commits from upstreamable code changes.

---

## Roadmap & Plan

See [plan.md](plan.md) for the full architecture audit, phased milestones (`M1`–`M5`), and risk mitigations, and [pr-plan.md](pr-plan.md) for the upstream PR cherry-pick plan and checklists. Always read both before starting work and keep both updated as tasks and commits complete.

---

## Local macOS Toolchain Note

- On this machine, Homebrew's `rustc` (`/opt/homebrew/bin`) precedes `~/.cargo/bin` in `PATH`.
- Cross-compilation scripts (`cargo zigbuild` for `aarch64-unknown-linux-gnu`) MUST prepend `$HOME/.cargo/bin` to `PATH` so `cargo` uses the `rustup` toolchain (which has `aarch64-unknown-linux-gnu` installed).
