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

echo 1 > /tmp/stay_awake
"$progdir/OpenNOW.sh" "$@"
status=$?
rm -f /tmp/stay_awake
exit "$status"
EOF
    if [[ -f "$root/opennow-handheld/assets/opennow-mark.png" ]]; then
        ssh "${ssh_opts[@]}" "$target" "cat > '$dest/icon.png'" < "$root/opennow-handheld/assets/opennow-mark.png"
    fi
    ssh "${ssh_opts[@]}" "$target" "chmod +x '$dest/launch.sh'"
fi

ssh "${ssh_opts[@]}" "$target" "chmod +x '$dest/OpenNOW.sh' '$dest/opennow/opennow-handheld' '$dest/opennow/opennow-core'"
echo "Deployed to ${target}:${dest}"
