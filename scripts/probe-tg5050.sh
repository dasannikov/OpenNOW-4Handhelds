#!/usr/bin/env bash
# Collects M1 hardware/OS/CedarC/PortMaster reconnaissance from a Trimui Smart Pro S (TG5050)
# over SSH (or locally on the device with --local) and writes a Markdown report.
#
# Usage:
#   TRIMUI_HOST=192.168.1.50 ./scripts/probe-tg5050.sh
#   ./scripts/probe-tg5050.sh --host 192.168.1.50 --user root --out docs/device-tg5050.md
#   ./scripts/probe-tg5050.sh --local --out /tmp/device-tg5050.md

set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
host="${TRIMUI_HOST:-}"
user="${TRIMUI_USER:-root}"
out="$root/docs/device-tg5050.md"
local_mode=false

while [[ $# -gt 0 ]]; do
    case "$1" in
        --host)
            host="$2"
            shift 2
            ;;
        --user)
            user="$2"
            shift 2
            ;;
        --out)
            out="$2"
            shift 2
            ;;
        --local)
            local_mode=true
            shift
            ;;
        -h|--help)
            echo "Usage: TRIMUI_HOST=<ip> $0 [--host <ip>] [--user <user>] [--out <path>] [--local]"
            exit 0
            ;;
        *)
            echo "Unknown argument: $1" >&2
            exit 1
            ;;
    esac
done

if [[ "$local_mode" == false && -z "$host" ]]; then
    echo "TRIMUI_HOST or --host <ip> is required (or pass --local on the device)" >&2
    exit 1
fi

probe_script() {
    cat <<'REMOTE_EOF'
#!/bin/sh
set -u

section() {
    printf '\n## %s\n\n' "$1"
}

code_start() {
    printf '```text\n'
}

code_end() {
    printf '```\n'
}

printf '# Trimui Smart Pro S (TG5050) Device Reconnaissance\n\n'
printf '* **Collected:** %s\n' "$(date -u '+%Y-%m-%d %H:%M:%S UTC' 2>/dev/null || date)"
printf '* **Hostname:** %s\n' "$(hostname 2>/dev/null || echo unknown)"

section "1. Kernel, OS, CPU & Memory"
code_start
uname -a 2>&1 || true
echo "--- /etc/os-release ---"
cat /etc/os-release 2>/dev/null || echo "(not present)"
echo "--- Trimui / Tina version files ---"
for vf in /etc/trimui* /usr/trimui/version* /etc/issue; do
    if [ -f "$vf" ]; then
        echo "=== $vf ==="
        cat "$vf" 2>/dev/null || true
    fi
done
echo "--- ldd --version ---"
if command -v ldd >/dev/null 2>&1; then
    (ldd --version 2>&1 | head -n 3) || true
else
    echo "(ldd not present)"
fi
echo "--- libc / dynamic loader ---"
ls -la /lib/ld-* /lib/libc* /usr/lib/libc* 2>/dev/null || true
if [ -e /lib/libc.so.6 ]; then
    /lib/libc.so.6 2>&1 | head -n 5 || true
    if command -v strings >/dev/null 2>&1; then
        echo "--- highest GLIBC_ symbols ---"
        strings /lib/libc.so.6 2>/dev/null | grep '^GLIBC_' | sort -V | tail -n 10 || true
    fi
fi
echo "--- df -h ---"
df -h 2>/dev/null || true
echo "--- free -h ---"
free -h 2>/dev/null || free -m 2>/dev/null || true
echo "--- cpu ---"
grep -E '^(processor|model name|Hardware|CPU architecture|BogoMIPS)' /proc/cpuinfo 2>/dev/null | head -n 24 || true
echo "--- cpufreq policies ---"
for pol in /sys/devices/system/cpu/cpufreq/policy*; do
    [ -d "$pol" ] || continue
    echo "$pol: min=$(cat "$pol/cpuinfo_min_freq" 2>/dev/null || echo n/a) max=$(cat "$pol/cpuinfo_max_freq" 2>/dev/null || echo n/a) cur=$(cat "$pol/scaling_cur_freq" 2>/dev/null || echo n/a) avail=$(cat "$pol/scaling_available_frequencies" 2>/dev/null || echo n/a)"
done
echo "--- MainUI process & env ---"
ps 2>/dev/null | grep -iE 'MainUI|trimui' | grep -v grep || echo "(MainUI not running)"
mainui_pid=""
if command -v pidof >/dev/null 2>&1; then
    mainui_pid="$(pidof MainUI 2>/dev/null | awk '{print $1}' || true)"
else
    mainui_pid="$(ps 2>/dev/null | awk '/[M]ainUI/{print $1; exit}' || true)"
fi
if [ -n "$mainui_pid" ] && [ -r "/proc/$mainui_pid/environ" ]; then
    echo "=== /proc/$mainui_pid/environ ==="
    tr '\0' '\n' < "/proc/$mainui_pid/environ" 2>/dev/null || true
fi
code_end

section "2. System & Vendor Libraries"
code_start
echo "--- /etc/ld.so.conf* ---"
cat /etc/ld.so.conf /etc/ld.so.conf.d/* 2>/dev/null || echo "(no ld.so.conf)"
for dir in /lib /usr/lib /usr/lib64 /usr/aarch64-linux-gnu /usr/trimui/lib; do
    if [ -d "$dir" ]; then
        echo "=== $dir ==="
        ls -la "$dir"/libSDL2* "$dir"/libopus* "$dir"/libasound* "$dir"/libEGL* "$dir"/libGLES* \
               "$dir"/libMali* "$dir"/libmali* "$dir"/libdrm* "$dir"/libgbm* \
               "$dir"/libvdecoder* "$dir"/libvideoengine* "$dir"/libcdc_* "$dir"/libsbm* \
               "$dir"/libfbm* "$dir"/libVE* "$dir"/libMemAdapter* "$dir"/libcedar* \
               "$dir"/libavcodec* "$dir"/libavformat* "$dir"/libavutil* "$dir"/libv4l* 2>/dev/null || echo "(no matching libs)"
    fi
done
echo "--- nested vendor/system shared libs ---"
find /lib /usr/lib /usr/trimui -maxdepth 3 \( -type f -o -type l \) -name 'lib*.so*' 2>/dev/null \
    | grep -iE 'mali|egl|gles|sdl|drm|gbm|cedar|cdc|vdec|video|sbm|fbm|memadapter|libve|v4l|avcodec|opus|asound|pipewire|pulse' \
    | sort -u || true
echo "--- SDL2 version & drivers ---"
if command -v sdl2-config >/dev/null 2>&1; then
    echo "sdl2-config --version: $(sdl2-config --version 2>/dev/null || echo n/a)"
else
    echo "(sdl2-config not present)"
fi
if command -v strings >/dev/null 2>&1; then
    for sdl in /lib/libSDL2-2.0.so* /usr/lib/libSDL2-2.0.so* /usr/trimui/lib/libSDL2-2.0.so*; do
        [ -e "$sdl" ] || continue
        [ -L "$sdl" ] && continue
        echo "=== drivers in $sdl ==="
        strings "$sdl" 2>/dev/null | grep -iE '^(kmsdrm|mali|wayland|x11|fbcon|offscreen|dummy|SDL_VIDEODRIVER)$' | sort -u || true
    done
else
    echo "(strings not available on target)"
fi
code_end

section "3. CedarC Shared Library Symbols & ABI"
code_start
cedar_libs="$(find /lib /usr/lib /usr/lib64 /usr/trimui -maxdepth 3 \( -type f -o -type l \) \
    \( -name 'libvdecoder*.so*' -o -name 'libvideoengine*.so*' -o -name 'libcdc_*.so*' \
       -o -name 'libsbm*.so*' -o -name 'libVE*.so*' -o -name 'libMemAdapter*.so*' \
       -o -name 'libcedar*.so*' \) 2>/dev/null | sort -u || true)"

if [ -z "$cedar_libs" ]; then
    echo "(no CedarC .so libraries found in standard paths)"
else
    command -v readelf >/dev/null 2>&1 || echo "(readelf not available on target)"
    for lib in $cedar_libs; do
        [ -L "$lib" ] && continue
        echo "=== $lib ==="
        if command -v readelf >/dev/null 2>&1; then
            readelf -d "$lib" 2>/dev/null | grep -E 'NEEDED|SONAME' || true
            readelf -wi "$lib" 2>/dev/null | grep -E 'VConfig|VideoStreamInfo|VideoPicture|nBufFd|SemTimedWait' | head -n 40 || true
        fi
        if command -v nm >/dev/null 2>&1; then
            nm -D "$lib" 2>/dev/null | grep -E 'CreateVideoDecoder|InitializeVideoDecoder|DestroyVideoDecoder|RequestVideoStreamBuffer|SubmitVideoStreamData|DecodeVideoStream|RequestPicture|ReturnPicture|AddVDPlugin|SemTimedWait|VideoStream|ResetVideoDecoder' | head -n 60 || true
        else
            echo "(nm not available on target)"
        fi
    done
fi
code_end

section "4. GPU, Video, DRM, DMA-BUF & Kernel Drivers"
code_start
ls -la /dev/mali* /dev/dri /dev/fb* /dev/disp* /dev/cedar_dev /dev/dma_heap /dev/ion /dev/video* /dev/media* 2>&1 || true
echo "--- /sys/class/graphics/fb0 ---"
for fb_attr in virtual_size modes bits_per_pixel; do
    if [ -r "/sys/class/graphics/fb0/$fb_attr" ]; then
        echo "fb0/$fb_attr: $(tr '\n' ' ' < "/sys/class/graphics/fb0/$fb_attr")"
    fi
done
echo "--- /sys/class/video4linux ---"
for v in /sys/class/video4linux/*/name; do
    [ -e "$v" ] || continue
    echo "$v: $(cat "$v" 2>/dev/null || echo n/a)"
done
if command -v v4l2-ctl >/dev/null 2>&1; then
    echo "--- v4l2-ctl --list-devices ---"
    v4l2-ctl --list-devices 2>&1 || true
fi
echo "--- /sys/class/drm modes ---"
for m in /sys/class/drm/*/modes; do
    [ -e "$m" ] || continue
    echo "$m: $(tr '\n' ' ' < "$m")"
done
echo "--- lsmod / /proc/modules ---"
lsmod 2>&1 || cat /proc/modules 2>/dev/null || true
echo "--- dmesg (filtered) ---"
dmesg 2>&1 | grep -iE 'cedar|ve_|sunxi-ve|vpu|mali|panfrost|drm|disp|fb0|v4l|video|dma|ion|heap|wlan|wifi|snd|audio|alsa|codec' | head -n 150 || true
code_end

section "5. Input, Audio, Wi-Fi & Battery"
code_start
echo "--- /proc/bus/input/devices ---"
cat /proc/bus/input/devices 2>/dev/null || true
echo "--- aplay -l ---"
aplay -l 2>&1 || true
echo "--- audio daemons ---"
ps 2>/dev/null | grep -E 'pipewire|wireplumber|pulseaudio' | grep -v grep || echo "(none running)"
echo "--- wlan0 power_save ---"
iw dev wlan0 get power_save 2>&1 || true
echo "--- /sys/class/power_supply ---"
for ps_dir in /sys/class/power_supply/*; do
    [ -d "$ps_dir" ] || continue
    echo "$ps_dir: capacity=$(cat "$ps_dir/capacity" 2>/dev/null || echo n/a) status=$(cat "$ps_dir/status" 2>/dev/null || echo n/a)"
done
code_end

section "6. PortMaster & Stock App Paths"
code_start
for p in /userdata/system/.local/share/PortMaster /userdata/roms/ports /mnt/SDCARD/Data/.local/share/PortMaster /mnt/SDCARD/Apps /usr/trimui/apps /usr/trimui/bin /opt/system/Tools/PortMaster /opt/tools/PortMaster /roms/ports/PortMaster; do
    if [ -e "$p" ]; then
        echo "EXISTS: $p"
        ls -la "$p" 2>/dev/null | head -n 20 || true
    else
        echo "MISSING: $p"
    fi
done
echo "--- Sample Stock Apps (/mnt/SDCARD/Apps/*) ---"
app_count=0
for app_dir in /mnt/SDCARD/Apps/*; do
    [ -d "$app_dir" ] || continue
    app_count=$((app_count + 1))
    [ "$app_count" -le 2 ] || break
    echo "=== $app_dir ==="
    if [ -f "$app_dir/config.json" ]; then
        echo "-- config.json --"
        cat "$app_dir/config.json" 2>/dev/null || true
    fi
    if [ -f "$app_dir/launch.sh" ]; then
        echo "-- launch.sh (head -n 40) --"
        head -n 40 "$app_dir/launch.sh" 2>/dev/null || true
    fi
done
[ "$app_count" -eq 0 ] && echo "(no apps found under /mnt/SDCARD/Apps)"
code_end
REMOTE_EOF
}

mkdir -p "$(dirname "$out")"
if [[ "$local_mode" == true ]]; then
    probe_script | sh > "$out"
else
    probe_script | ssh -o StrictHostKeyChecking=accept-new -o ConnectTimeout=10 "${user}@${host}" 'sh -s' > "$out"
fi

echo "Wrote Trimui Smart Pro S reconnaissance report to: $out"
