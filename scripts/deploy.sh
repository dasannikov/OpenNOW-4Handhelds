#!/usr/bin/env bash
# Deploy a Trimui build (build-trimui/ by default) over SSH/rsync.
#
# Usage:
#   TRIMUI_HOST=192.168.1.50 ./scripts/deploy.sh
#   ./scripts/deploy.sh --host 192.168.1.50 --stock

set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
host="${TRIMUI_HOST:-}"
user="${TRIMUI_USER:-root}"
dest="${TRIMUI_DEST:-}"
build_dir="$root/build-trimui"
stock_mode=false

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
        --dest)
            dest="$2"
            shift 2
            ;;
        --build-dir)
            build_dir="$2"
            shift 2
            ;;
        --stock)
            stock_mode=true
            shift
            ;;
        -h|--help)
            echo "Usage: TRIMUI_HOST=<ip> $0 [--host <ip>] [--user <user>] [--dest <path>] [--stock] [--build-dir <dir>]"
            exit 0
            ;;
        *)
            echo "Unknown argument: $1" >&2
            exit 1
            ;;
    esac
done

if [[ -z "$dest" ]]; then
    if [[ "$stock_mode" == true ]]; then
        dest="/mnt/UDISK/Apps/OpenNOW"
    else
        dest="/userdata/roms/ports"
    fi
fi

if [[ -z "$host" ]]; then
    echo "TRIMUI_HOST or --host <ip> is required" >&2
    exit 1
fi

if [[ ! -d "$build_dir/opennow" || ! -f "$build_dir/OpenNOW.sh" ]]; then
    echo "Missing build output in $build_dir; run ./build.sh trimui first" >&2
    exit 1
fi

target="${user}@${host}"
ssh_opts=(-o StrictHostKeyChecking=accept-new -o ConnectTimeout=10)
echo "Deploying $build_dir -> ${target}:${dest} (stock=${stock_mode})"
ssh "${ssh_opts[@]}" "$target" "mkdir -p '$dest/opennow'"

if ssh "${ssh_opts[@]}" "$target" 'command -v rsync >/dev/null 2>&1'; then
    rsync -avz -e "ssh ${ssh_opts[*]}" --delete \
        --exclude 'data/' \
        --exclude 'log.txt' \
        --exclude 'stream.json' \
        "$build_dir/opennow/" "${target}:${dest}/opennow/"
    rsync -avz -e "ssh ${ssh_opts[*]}" "$build_dir/OpenNOW.sh" "${target}:${dest}/OpenNOW.sh"
    if ssh "${ssh_opts[@]}" "$target" "[ ! -f '$dest/opennow/stream.json' ]"; then
        rsync -avz -e "ssh ${ssh_opts[*]}" "$build_dir/opennow/stream.json" "${target}:${dest}/opennow/stream.json"
    fi
else
    COPYFILE_DISABLE=1 tar -C "$build_dir/opennow" \
        --exclude='data' \
        --exclude='log.txt' \
        --exclude='stream.json' \
        -cf - . | ssh "${ssh_opts[@]}" "$target" "rm -f '$dest/opennow/opennow-handheld' '$dest/opennow/opennow-core' && tar -C '$dest/opennow' -xf -"
    tr -d '\r' < "$build_dir/OpenNOW.sh" | ssh "${ssh_opts[@]}" "$target" "cat > '$dest/OpenNOW.sh'"
    if ssh "${ssh_opts[@]}" "$target" "[ ! -f '$dest/opennow/stream.json' ]"; then
        ssh "${ssh_opts[@]}" "$target" "cat > '$dest/opennow/stream.json'" < "$build_dir/opennow/stream.json"
    fi
fi

if [[ "$stock_mode" == true ]]; then
    cat <<'EOF' | ssh "${ssh_opts[@]}" "$target" "cat > '$dest/config.json'"
{
  "label": "OpenNOW",
  "icon": "icon.png",
  "icontop": "icon.png",
  "launch": "launch.sh",
  "description": "GeForce NOW native client"
}
EOF
    cat <<'EOF' | ssh "${ssh_opts[@]}" "$target" "cat > '$dest/launch.sh'"
#!/bin/sh
progdir="$(cd "$(dirname "$0")" && pwd)"
cd "$progdir" || exit 1

if [ -z "${SDL_GAMECONTROLLERCONFIG:-}" ]; then
  export SDL_GAMECONTROLLERCONFIG="0300a3845e0400008e02000014010000,TRIMUI Player1,a:b1,b:b0,back:b6,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,dpup:h0.1,guide:b8,leftshoulder:b4,leftstick:b9,lefttrigger:a2,leftx:a0,lefty:a1,rightshoulder:b5,rightstick:b10,righttrigger:a5,rightx:a3,righty:a4,start:b7,x:b3,y:b2,platform:Linux"
fi

OPENNOW_POWER_PROFILE="${OPENNOW_POWER_PROFILE:-1}"
power_restored=0
stopped_cpusave_pids=""

P0="/sys/devices/system/cpu/cpufreq/policy0"
P4="/sys/devices/system/cpu/cpufreq/policy4"
DMC="/sys/class/devfreq/3120000.dmcfreq"
GPU="/sys/class/devfreq/1800000.gpu"
LED_SCALE="/sys/class/led_anim/max_scale"

orig_p0_gov=""; orig_p0_min=""; orig_p0_max=""
orig_p4_gov=""; orig_p4_min=""; orig_p4_max=""
orig_dmc_min=""; orig_dmc_max=""; orig_dmc_gov=""
orig_gpu_max=""
orig_led_scale=""

save_val() {
  var_name="$1"
  node_path="$2"
  val=""
  if [ -r "$node_path" ]; then
    val=$(cat "$node_path" 2>/dev/null || true)
  fi
  eval "$var_name=\$val"
}

apply_val() {
  node_path="$1"
  val="$2"
  if [ -w "$node_path" ] && [ -n "$val" ]; then
    printf '%s\n' "$val" > "$node_path" 2>/dev/null || true
  fi
}

restore_power() {
  [ "$power_restored" -eq 1 ] && return 0
  power_restored=1

  [ -n "$orig_led_scale" ] && apply_val "$LED_SCALE" "$orig_led_scale"
  [ -n "$orig_gpu_max" ] && apply_val "$GPU/max_freq" "$orig_gpu_max"
  [ -n "$orig_dmc_max" ] && apply_val "$DMC/max_freq" "$orig_dmc_max"
  [ -n "$orig_dmc_min" ] && apply_val "$DMC/min_freq" "$orig_dmc_min"
  [ -n "$orig_dmc_gov" ] && apply_val "$DMC/governor" "$orig_dmc_gov"
  [ -n "$orig_p4_max" ] && apply_val "$P4/scaling_max_freq" "$orig_p4_max"
  [ -n "$orig_p4_min" ] && apply_val "$P4/scaling_min_freq" "$orig_p4_min"
  [ -n "$orig_p4_gov" ] && apply_val "$P4/scaling_governor" "$orig_p4_gov"
  [ -n "$orig_p0_max" ] && apply_val "$P0/scaling_max_freq" "$orig_p0_max"
  [ -n "$orig_p0_min" ] && apply_val "$P0/scaling_min_freq" "$orig_p0_min"
  [ -n "$orig_p0_gov" ] && apply_val "$P0/scaling_governor" "$orig_p0_gov"

  for pid in $stopped_cpusave_pids; do
    kill -CONT "$pid" 2>/dev/null || true
  done
  rm -f /tmp/stay_awake
}

apply_power_profile() {
  [ "$OPENNOW_POWER_PROFILE" = "1" ] || return 0

  stopped_cpusave_pids=$(ps 2>/dev/null | awk '/[c]om\.trimui\.cpusave\.sh/{print $1}' | tr '\n' ' ')
  for pid in $stopped_cpusave_pids; do
    kill -STOP "$pid" 2>/dev/null || true
  done

  if [ -d "$P0" ]; then
    save_val orig_p0_gov "$P0/scaling_governor"
    save_val orig_p0_min "$P0/scaling_min_freq"
    save_val orig_p0_max "$P0/scaling_max_freq"
    apply_val "$P0/scaling_governor" "schedutil"
    apply_val "$P0/scaling_min_freq" "408000"
    apply_val "$P0/scaling_max_freq" "${OPENNOW_CPU0_MAX:-936000}"
  fi

  if [ -d "$P4" ]; then
    save_val orig_p4_gov "$P4/scaling_governor"
    save_val orig_p4_min "$P4/scaling_min_freq"
    save_val orig_p4_max "$P4/scaling_max_freq"
    apply_val "$P4/scaling_governor" "schedutil"
    apply_val "$P4/scaling_min_freq" "408000"
    apply_val "$P4/scaling_max_freq" "${OPENNOW_CPU4_MAX:-1008000}"
  fi

  if [ -d "$DMC" ]; then
    save_val orig_dmc_min "$DMC/min_freq"
    save_val orig_dmc_max "$DMC/max_freq"
    save_val orig_dmc_gov "$DMC/governor"
    apply_val "$DMC/min_freq" "${OPENNOW_DMC_MIN:-480000000}"
    apply_val "$DMC/max_freq" "${OPENNOW_DMC_MAX:-800000000}"
    apply_val "$DMC/governor" "${OPENNOW_DMC_GOV:-sunxi_actmon}"
  fi

  if [ -d "$GPU" ]; then
    save_val orig_gpu_max "$GPU/max_freq"
    apply_val "$GPU/max_freq" "${OPENNOW_GPU_MAX:-300000000}"
  fi

  if [ "${OPENNOW_LED_OFF:-0}" = "1" ] && [ -w "$LED_SCALE" ]; then
    save_val orig_led_scale "$LED_SCALE"
    apply_val "$LED_SCALE" "0"
  fi
}

trap restore_power EXIT INT TERM HUP
apply_power_profile

echo 1 > /tmp/stay_awake
"$progdir/OpenNOW.sh" "$@"
status=$?
restore_power
exit "$status"
EOF
    stock_icon="$root/opennow-handheld/assets/trimui-icon.png"
    [[ -f "$stock_icon" ]] || stock_icon="$root/opennow-handheld/assets/opennow-mark.png"
    if [[ -f "$stock_icon" ]]; then
        ssh "${ssh_opts[@]}" "$target" "cat > '$dest/icon.png'" < "$stock_icon"
    fi
    ssh "${ssh_opts[@]}" "$target" "chmod +x '$dest/launch.sh'"
fi

ssh "${ssh_opts[@]}" "$target" "chmod +x '$dest/OpenNOW.sh' '$dest/opennow/opennow-handheld' '$dest/opennow/opennow-core'"
echo "Deployed to ${target}:${dest}"
