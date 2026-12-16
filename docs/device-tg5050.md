# Trimui Smart Pro S (TG5050) Device Reconnaissance

* **Collected:** 2026-12-14 19:35:39 UTC
* **Hostname:** Longan

## 1. Kernel, OS, CPU & Memory

```text
Linux Longan 5.15.147 #82 SMP PREEMPT Mon Feb 2 14:12:03 CST 2026 aarch64 GNU/Linux
--- /etc/os-release ---
NAME=Buildroot
VERSION=2022.05
ID=buildroot
VERSION_ID=2022.05
PRETTY_NAME="Buildroot 2022.05"
--- Trimui / Tina version files ---
=== /etc/issue ===
Welcome to Allwinner Longan Platform
--- ldd --version ---
ldd (GNU) 2.33
Copyright (C) 2021 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
--- libc / dynamic loader ---
-rwxrwx---    1 root     root        191336 Feb  2  2026 /lib/ld-linux-aarch64.so.1
-rwxrwx---    1 root     root       1429520 Feb  2  2026 /lib/libc-2.33.so
lrwxrwxrwx    1 root     root            12 Nov  8  2025 /lib/libc.so.6 -> libc-2.33.so
-rwxrwx---    1 root     root         34856 Feb  2  2026 /lib/libcrypt-2.33.so
lrwxrwxrwx    1 root     root            16 Nov  8  2025 /lib/libcrypt.so.1 -> libcrypt-2.33.so
lrwxrwxrwx    1 root     root            29 Nov  8  2025 /usr/lib/libcairo-gobject.so -> libcairo-gobject.so.2.11600.0
lrwxrwxrwx    1 root     root            29 Nov  8  2025 /usr/lib/libcairo-gobject.so.2 -> libcairo-gobject.so.2.11600.0
-rwxrwx---    1 root     root         34512 Feb  2  2026 /usr/lib/libcairo-gobject.so.2.11600.0
lrwxrwxrwx    1 root     root            21 Nov  8  2025 /usr/lib/libcairo.so -> libcairo.so.2.11600.0
lrwxrwxrwx    1 root     root            21 Nov  8  2025 /usr/lib/libcairo.so.2 -> libcairo.so.2.11600.0
-rwxrwx---    1 root     root        671768 Feb  2  2026 /usr/lib/libcairo.so.2.11600.0
lrwxrwxrwx    1 root     root            19 Nov  8  2025 /usr/lib/libcdaudio.so -> libcdaudio.so.1.0.0
lrwxrwxrwx    1 root     root            19 Nov  8  2025 /usr/lib/libcdaudio.so.1 -> libcdaudio.so.1.0.0
-rwxrwx---    1 root     root         67296 Feb  2  2026 /usr/lib/libcdaudio.so.1.0.0
-rwxrwx---    1 root     root         71416 Feb  2  2026 /usr/lib/libcdc_base.so
lrwxrwxrwx    1 root     root            16 Nov  8  2025 /usr/lib/libcddb.so -> libcddb.so.2.2.3
lrwxrwxrwx    1 root     root            16 Nov  8  2025 /usr/lib/libcddb.so.2 -> libcddb.so.2.2.3
-rwxrwx---    1 root     root         67392 Feb  2  2026 /usr/lib/libcddb.so.2.2.3
-rwxrwx---    1 root     root         95104 Feb  2  2026 /usr/lib/libcde_muxer.so
-rwxrwx---    1 root     root        100512 Feb  2  2026 /usr/lib/libcdx_base.so
-rwxrwx---    1 root     root         30336 Feb  2  2026 /usr/lib/libcdx_common.so
-rwxrwx---    1 root     root         18184 Feb  2  2026 /usr/lib/libcdx_ion.so
-rwxrwx---    1 root     root        177944 Feb  2  2026 /usr/lib/libcdx_muxer.so
-rwxrwx---    1 root     root       1420472 Feb  2  2026 /usr/lib/libcdx_parser.so
-rwxrwx---    1 root     root        247864 Feb  2  2026 /usr/lib/libcdx_playback.so
-rwxrwx---    1 root     root        388728 Feb  2  2026 /usr/lib/libcdx_stream.so
-rwxrwx---    1 root     root        141400 Feb  2  2026 /usr/lib/libcedare.so
-rwxrwx---    1 root     root        560576 Feb  2  2026 /usr/lib/libcedarse.so
lrwxrwxrwx    1 root     root            13 Nov  8  2025 /usr/lib/libcjson.so -> libcjson.so.1
lrwxrwxrwx    1 root     root            18 Nov  8  2025 /usr/lib/libcjson.so.1 -> libcjson.so.1.7.15
-rwxrwx---    1 root     root         30360 Feb  2  2026 /usr/lib/libcjson.so.1.7.15
lrwxrwxrwx    1 root     root            15 Nov  8  2025 /usr/lib/libcom_err.so -> libcom_err.so.2
lrwxrwxrwx    1 root     root            17 Nov  8  2025 /usr/lib/libcom_err.so.2 -> libcom_err.so.2.1
-rwxrwx---    1 root     root         14032 Feb  2  2026 /usr/lib/libcom_err.so.2.1
lrwxrwxrwx    1 root     root            21 Nov  8  2025 /usr/lib/libconfig++.so -> libconfig++.so.11.0.2
lrwxrwxrwx    1 root     root            21 Nov  8  2025 /usr/lib/libconfig++.so.11 -> libconfig++.so.11.0.2
-rwxrwx---    1 root     root         91952 Feb  2  2026 /usr/lib/libconfig++.so.11.0.2
lrwxrwxrwx    1 root     root            19 Nov  8  2025 /usr/lib/libconfig.so -> libconfig.so.11.0.2
lrwxrwxrwx    1 root     root            19 Nov  8  2025 /usr/lib/libconfig.so.11 -> libconfig.so.11.0.2
-rwxrwx---    1 root     root         46720 Feb  2  2026 /usr/lib/libconfig.so.11.0.2
lrwxrwxrwx    1 root     root            16 Nov  8  2025 /usr/lib/libcrypto.so -> libcrypto.so.1.1
-rwxrwx---    1 root     root       2473600 Feb  2  2026 /usr/lib/libcrypto.so.1.1
lrwxrwxrwx    1 root     root            11 Nov  8  2025 /usr/lib/libcue.so -> libcue.so.2
lrwxrwxrwx    1 root     root            15 Nov  8  2025 /usr/lib/libcue.so.2 -> libcue.so.2.2.1
-rwxrwx---    1 root     root         38616 Feb  2  2026 /usr/lib/libcue.so.2.2.1
lrwxrwxrwx    1 root     root            15 Nov  8  2025 /usr/lib/libcuefile.so -> libcuefile.so.0
lrwxrwxrwx    1 root     root            19 Nov  8  2025 /usr/lib/libcuefile.so.0 -> libcuefile.so.0.0.0
-rwxrwx---    1 root     root         71400 Feb  2  2026 /usr/lib/libcuefile.so.0.0.0
lrwxrwxrwx    1 root     root            16 Nov  8  2025 /usr/lib/libcurl.so -> libcurl.so.4.8.0
lrwxrwxrwx    1 root     root            16 Nov  8  2025 /usr/lib/libcurl.so.4 -> libcurl.so.4.8.0
-rwxrwx---    1 root     root        521464 Feb  2  2026 /usr/lib/libcurl.so.4.8.0
lrwxrwxrwx    1 root     root            17 Nov  8  2025 /usr/lib/libcurses.so -> libncurses.so.6.1
GNU C Library (GNU) release release version 2.33.
Copyright (C) 2021 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.
There is NO warranty; not even for MERCHANTABILITY or FITNESS FOR A
PARTICULAR PURPOSE.
--- highest GLIBC_ symbols ---
GLIBC_2.24
GLIBC_2.25
GLIBC_2.26
GLIBC_2.27
GLIBC_2.28
GLIBC_2.29
GLIBC_2.30
GLIBC_2.32
GLIBC_2.33
GLIBC_PRIVATE
--- df -h ---
Filesystem                Size      Used Available Use% Mounted on
/dev/root                 1.9G    453.2M      1.5G  23% /
tmpfs                   481.4M   1008.0K    480.5M   0% /tmp
tmpfs                   481.4M    184.0K    481.3M   0% /run
devtmpfs                416.4M         0    416.4M   0% /dev
cgroup                  481.4M         0    481.4M   0% /sys/fs/cgroup
/dev/mmcblk0p6            4.9G     72.0K      4.6G   0% /mnt/UDISK
--- free -h ---
              total        used        free      shared  buff/cache   available
Mem:         962.9M      388.8M      474.8M        1.2M       99.3M      557.4M
Swap:             0           0           0
--- cpu ---
processor	: 0
BogoMIPS	: 48.00
CPU architecture: 8
processor	: 1
BogoMIPS	: 48.00
CPU architecture: 8
processor	: 4
BogoMIPS	: 48.00
CPU architecture: 8
--- cpufreq policies ---
/sys/devices/system/cpu/cpufreq/policy0: min=408000 max=1416000 cur=1128000 avail=408000 672000 792000 936000 1032000 1128000 1224000 1320000 1416000 
/sys/devices/system/cpu/cpufreq/policy4: min=408000 max=2160000 cur=1200000 avail=408000 672000 840000 1008000 1200000 1344000 1488000 1584000 1680000 1800000 1992000 2088000 2160000 
--- MainUI process & env ---
 1161 root     {runtrimui.sh} /bin/sh /usr/trimui/bin/runtrimui.sh
 1487 root     trimui_inputd
 1517 root     trimui_scened
 3575 root     /usr/trimui/osd/trimui_osdd
 9347 root     ./MainUI
=== /proc/9347/environ ===
SHELL=/bin/sh
bt_mac=
snum=20c7423002450821d9a
mbr_offset=1032192
selinux=0
PWD=/usr/trimui/bin
wifi_mac=
HOME=/mnt/UDISK
uboot_backup=ubootA
uboot_message=2018.07(12/14/2025-18:37:18)
mac_addr=
boot_type=2
TERM=vt102
USER=root
SHLVL=2
specialstr=
LD_LIBRARY_PATH=/usr/trimui/lib
bootreason=button
partitions=boot-resource@mmcblk0p1:env@mmcblk0p2:boot@mmcblk0p3:rootfs@mmcblk0p4:boot@mmcblk0p5:UDISK@mmcblk0p6
PATH=/usr/trimui/bin:/sbin:/usr/sbin:/bin:/usr/bin
OLDPWD=/usr/trimui/osd
_=./MainUI
```

## 2. System & Vendor Libraries

```text
--- /etc/ld.so.conf* ---
(no ld.so.conf)
=== /lib ===
(no matching libs)
=== /usr/lib ===
lrwxrwxrwx    1 root     root            11 Nov  8  2025 /usr/lib/libEGL.so -> libEGL.so.1
lrwxrwxrwx    1 root     root            15 Nov  8  2025 /usr/lib/libEGL.so.1 -> libEGL.so.1.4.0
-rwxrwx---    1 root     root          5864 Feb  2  2026 /usr/lib/libEGL.so.1.4.0
lrwxrwxrwx    1 root     root            17 Nov  8  2025 /usr/lib/libGLESv1_CM.so -> libGLESv1_CM.so.1
lrwxrwxrwx    1 root     root            21 Nov  8  2025 /usr/lib/libGLESv1_CM.so.1 -> libGLESv1_CM.so.1.1.0
-rwxrwx---    1 root     root          5864 Feb  2  2026 /usr/lib/libGLESv1_CM.so.1.1.0
lrwxrwxrwx    1 root     root            14 Nov  8  2025 /usr/lib/libGLESv2.so -> libGLESv2.so.2
lrwxrwxrwx    1 root     root            18 Nov  8  2025 /usr/lib/libGLESv2.so.2 -> libGLESv2.so.2.1.0
-rwxrwx---    1 root     root          5864 Feb  2  2026 /usr/lib/libGLESv2.so.2.1.0
-rwxrwx---    1 root     root         22336 Feb  2  2026 /usr/lib/libMemAdapter.so
lrwxrwxrwx    1 root     root            23 Dec 14  2025 /usr/lib/libSDL2-2.0.so.0 -> libSDL2-2.0.so.0.3200.6
-rwxr-xr-x    1 root     root       1345664 Feb  2  2026 /usr/lib/libSDL2-2.0.so.0.3200.6
lrwxrwxrwx    1 root     root            23 Dec 14  2025 /usr/lib/libSDL2.so -> libSDL2-2.0.so.0.3200.6
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib/libSDL2_gfx-1.0.so.0 -> libSDL2_gfx-1.0.so.0.0.2
-rwxrwx---    1 root     root         61096 Feb  2  2026 /usr/lib/libSDL2_gfx-1.0.so.0.0.2
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib/libSDL2_gfx.so -> libSDL2_gfx-1.0.so.0.0.2
lrwxrwxrwx    1 root     root            26 Nov  8  2025 /usr/lib/libSDL2_image-2.0.so.0 -> libSDL2_image-2.0.so.0.2.3
-rwxrwx---    1 root     root        108400 Feb  2  2026 /usr/lib/libSDL2_image-2.0.so.0.2.3
lrwxrwxrwx    1 root     root            26 Nov  8  2025 /usr/lib/libSDL2_image.so -> libSDL2_image-2.0.so.0.2.3
lrwxrwxrwx    1 root     root            26 Nov  8  2025 /usr/lib/libSDL2_mixer-2.0.so.0 -> libSDL2_mixer-2.0.so.0.2.2
-rwxrwx---    1 root     root        109120 Feb  2  2026 /usr/lib/libSDL2_mixer-2.0.so.0.2.2
lrwxrwxrwx    1 root     root            26 Nov  8  2025 /usr/lib/libSDL2_mixer.so -> libSDL2_mixer-2.0.so.0.2.2
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib/libSDL2_net-2.0.so.0 -> libSDL2_net-2.0.so.0.0.1
-rwxrwx---    1 root     root         18048 Feb  2  2026 /usr/lib/libSDL2_net-2.0.so.0.0.1
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib/libSDL2_net.so -> libSDL2_net-2.0.so.0.0.1
lrwxrwxrwx    1 root     root            25 Nov  8  2025 /usr/lib/libSDL2_ttf-2.0.so.0 -> libSDL2_ttf-2.0.so.0.18.0
-rwxrwx---    1 root     root         42632 Feb  2  2026 /usr/lib/libSDL2_ttf-2.0.so.0.18.0
lrwxrwxrwx    1 root     root            25 Nov  8  2025 /usr/lib/libSDL2_ttf.so -> libSDL2_ttf-2.0.so.0.18.0
-rwxrwx---    1 root     root         54232 Feb  2  2026 /usr/lib/libVE.so
lrwxrwxrwx    1 root     root            18 Nov  8  2025 /usr/lib/libasound.so -> libasound.so.2.0.0
lrwxrwxrwx    1 root     root            18 Nov  8  2025 /usr/lib/libasound.so.2 -> libasound.so.2.0.0
-rwxrwx---    1 root     root       1005904 Feb  2  2026 /usr/lib/libasound.so.2.0.0
lrwxrwxrwx    1 root     root            23 Nov  8  2025 /usr/lib/libavcodec.so -> libavcodec.so.60.31.102
lrwxrwxrwx    1 root     root            23 Nov  8  2025 /usr/lib/libavcodec.so.60 -> libavcodec.so.60.31.102
-rwxrwx---    1 root     root      12191504 Feb  2  2026 /usr/lib/libavcodec.so.60.31.102
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib/libavformat.so -> libavformat.so.60.16.100
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib/libavformat.so.60 -> libavformat.so.60.16.100
-rwxrwx---    1 root     root       2877520 Feb  2  2026 /usr/lib/libavformat.so.60.16.100
lrwxrwxrwx    1 root     root            22 Nov  8  2025 /usr/lib/libavutil.so -> libavutil.so.58.29.100
lrwxrwxrwx    1 root     root            22 Nov  8  2025 /usr/lib/libavutil.so.58 -> libavutil.so.58.29.100
-rwxrwx---    1 root     root        767736 Feb  2  2026 /usr/lib/libavutil.so.58.29.100
-rwxrwx---    1 root     root         71416 Feb  2  2026 /usr/lib/libcdc_base.so
-rwxrwx---    1 root     root        141400 Feb  2  2026 /usr/lib/libcedare.so
-rwxrwx---    1 root     root        560576 Feb  2  2026 /usr/lib/libcedarse.so
lrwxrwxrwx    1 root     root            11 Nov  8  2025 /usr/lib/libdrm.so -> libdrm.so.2
lrwxrwxrwx    1 root     root            15 Nov  8  2025 /usr/lib/libdrm.so.2 -> libdrm.so.2.4.0
-rwxrwx---    1 root     root         79664 Feb  2  2026 /usr/lib/libdrm.so.2.4.0
-rwxrwx---    1 root     root         26320 Feb  2  2026 /usr/lib/libdrm_util.so
-rwxrwx---    1 root     root         46720 Feb  2  2026 /usr/lib/libfbm.so
lrwxrwxrwx    1 root     root            11 Nov  8  2025 /usr/lib/libgbm.so -> libgbm.so.1
lrwxrwxrwx    1 root     root            15 Nov  8  2025 /usr/lib/libgbm.so.1 -> libgbm.so.1.0.0
-rwxrwx---    1 root     root          5864 Feb  2  2026 /usr/lib/libgbm.so.1.0.0
lrwxrwxrwx    1 root     root            12 Nov  8  2025 /usr/lib/libmali.so -> libmali.so.0
lrwxrwxrwx    1 root     root            17 Nov  8  2025 /usr/lib/libmali.so.0 -> libmali.so.0.32.0
-rwxrwx---    1 root     root      49377264 Feb  2  2026 /usr/lib/libmali.so.0.32.0
lrwxrwxrwx    1 root     root            16 Nov  8  2025 /usr/lib/libopus.so -> libopus.so.0.8.0
lrwxrwxrwx    1 root     root            16 Nov  8  2025 /usr/lib/libopus.so.0 -> libopus.so.0.8.0
-rwxrwx---    1 root     root        296656 Feb  2  2026 /usr/lib/libopus.so.0.8.0
-rwxrwx---    1 root     root         83584 Feb  2  2026 /usr/lib/libsbm.so
-rwxrwx---    1 root     root         67336 Feb  2  2026 /usr/lib/libvdecoder.so
-rwxrwx---    1 root     root         30864 Feb  2  2026 /usr/lib/libvideoengine.so
(no matching libs)
=== /usr/lib64 ===
lrwxrwxrwx    1 root     root            11 Nov  8  2025 /usr/lib64/libEGL.so -> libEGL.so.1
lrwxrwxrwx    1 root     root            15 Nov  8  2025 /usr/lib64/libEGL.so.1 -> libEGL.so.1.4.0
-rwxrwx---    1 root     root          5864 Feb  2  2026 /usr/lib64/libEGL.so.1.4.0
lrwxrwxrwx    1 root     root            17 Nov  8  2025 /usr/lib64/libGLESv1_CM.so -> libGLESv1_CM.so.1
lrwxrwxrwx    1 root     root            21 Nov  8  2025 /usr/lib64/libGLESv1_CM.so.1 -> libGLESv1_CM.so.1.1.0
-rwxrwx---    1 root     root          5864 Feb  2  2026 /usr/lib64/libGLESv1_CM.so.1.1.0
lrwxrwxrwx    1 root     root            14 Nov  8  2025 /usr/lib64/libGLESv2.so -> libGLESv2.so.2
lrwxrwxrwx    1 root     root            18 Nov  8  2025 /usr/lib64/libGLESv2.so.2 -> libGLESv2.so.2.1.0
-rwxrwx---    1 root     root          5864 Feb  2  2026 /usr/lib64/libGLESv2.so.2.1.0
-rwxrwx---    1 root     root         22336 Feb  2  2026 /usr/lib64/libMemAdapter.so
lrwxrwxrwx    1 root     root            23 Dec 14  2025 /usr/lib64/libSDL2-2.0.so.0 -> libSDL2-2.0.so.0.3200.6
-rwxr-xr-x    1 root     root       1345664 Feb  2  2026 /usr/lib64/libSDL2-2.0.so.0.3200.6
lrwxrwxrwx    1 root     root            23 Dec 14  2025 /usr/lib64/libSDL2.so -> libSDL2-2.0.so.0.3200.6
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib64/libSDL2_gfx-1.0.so.0 -> libSDL2_gfx-1.0.so.0.0.2
-rwxrwx---    1 root     root         61096 Feb  2  2026 /usr/lib64/libSDL2_gfx-1.0.so.0.0.2
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib64/libSDL2_gfx.so -> libSDL2_gfx-1.0.so.0.0.2
lrwxrwxrwx    1 root     root            26 Nov  8  2025 /usr/lib64/libSDL2_image-2.0.so.0 -> libSDL2_image-2.0.so.0.2.3
-rwxrwx---    1 root     root        108400 Feb  2  2026 /usr/lib64/libSDL2_image-2.0.so.0.2.3
lrwxrwxrwx    1 root     root            26 Nov  8  2025 /usr/lib64/libSDL2_image.so -> libSDL2_image-2.0.so.0.2.3
lrwxrwxrwx    1 root     root            26 Nov  8  2025 /usr/lib64/libSDL2_mixer-2.0.so.0 -> libSDL2_mixer-2.0.so.0.2.2
-rwxrwx---    1 root     root        109120 Feb  2  2026 /usr/lib64/libSDL2_mixer-2.0.so.0.2.2
lrwxrwxrwx    1 root     root            26 Nov  8  2025 /usr/lib64/libSDL2_mixer.so -> libSDL2_mixer-2.0.so.0.2.2
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib64/libSDL2_net-2.0.so.0 -> libSDL2_net-2.0.so.0.0.1
-rwxrwx---    1 root     root         18048 Feb  2  2026 /usr/lib64/libSDL2_net-2.0.so.0.0.1
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib64/libSDL2_net.so -> libSDL2_net-2.0.so.0.0.1
lrwxrwxrwx    1 root     root            25 Nov  8  2025 /usr/lib64/libSDL2_ttf-2.0.so.0 -> libSDL2_ttf-2.0.so.0.18.0
-rwxrwx---    1 root     root         42632 Feb  2  2026 /usr/lib64/libSDL2_ttf-2.0.so.0.18.0
lrwxrwxrwx    1 root     root            25 Nov  8  2025 /usr/lib64/libSDL2_ttf.so -> libSDL2_ttf-2.0.so.0.18.0
-rwxrwx---    1 root     root         54232 Feb  2  2026 /usr/lib64/libVE.so
lrwxrwxrwx    1 root     root            18 Nov  8  2025 /usr/lib64/libasound.so -> libasound.so.2.0.0
lrwxrwxrwx    1 root     root            18 Nov  8  2025 /usr/lib64/libasound.so.2 -> libasound.so.2.0.0
-rwxrwx---    1 root     root       1005904 Feb  2  2026 /usr/lib64/libasound.so.2.0.0
lrwxrwxrwx    1 root     root            23 Nov  8  2025 /usr/lib64/libavcodec.so -> libavcodec.so.60.31.102
lrwxrwxrwx    1 root     root            23 Nov  8  2025 /usr/lib64/libavcodec.so.60 -> libavcodec.so.60.31.102
-rwxrwx---    1 root     root      12191504 Feb  2  2026 /usr/lib64/libavcodec.so.60.31.102
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib64/libavformat.so -> libavformat.so.60.16.100
lrwxrwxrwx    1 root     root            24 Nov  8  2025 /usr/lib64/libavformat.so.60 -> libavformat.so.60.16.100
-rwxrwx---    1 root     root       2877520 Feb  2  2026 /usr/lib64/libavformat.so.60.16.100
lrwxrwxrwx    1 root     root            22 Nov  8  2025 /usr/lib64/libavutil.so -> libavutil.so.58.29.100
lrwxrwxrwx    1 root     root            22 Nov  8  2025 /usr/lib64/libavutil.so.58 -> libavutil.so.58.29.100
-rwxrwx---    1 root     root        767736 Feb  2  2026 /usr/lib64/libavutil.so.58.29.100
-rwxrwx---    1 root     root         71416 Feb  2  2026 /usr/lib64/libcdc_base.so
-rwxrwx---    1 root     root        141400 Feb  2  2026 /usr/lib64/libcedare.so
-rwxrwx---    1 root     root        560576 Feb  2  2026 /usr/lib64/libcedarse.so
lrwxrwxrwx    1 root     root            11 Nov  8  2025 /usr/lib64/libdrm.so -> libdrm.so.2
lrwxrwxrwx    1 root     root            15 Nov  8  2025 /usr/lib64/libdrm.so.2 -> libdrm.so.2.4.0
-rwxrwx---    1 root     root         79664 Feb  2  2026 /usr/lib64/libdrm.so.2.4.0
-rwxrwx---    1 root     root         26320 Feb  2  2026 /usr/lib64/libdrm_util.so
-rwxrwx---    1 root     root         46720 Feb  2  2026 /usr/lib64/libfbm.so
lrwxrwxrwx    1 root     root            11 Nov  8  2025 /usr/lib64/libgbm.so -> libgbm.so.1
lrwxrwxrwx    1 root     root            15 Nov  8  2025 /usr/lib64/libgbm.so.1 -> libgbm.so.1.0.0
-rwxrwx---    1 root     root          5864 Feb  2  2026 /usr/lib64/libgbm.so.1.0.0
lrwxrwxrwx    1 root     root            12 Nov  8  2025 /usr/lib64/libmali.so -> libmali.so.0
lrwxrwxrwx    1 root     root            17 Nov  8  2025 /usr/lib64/libmali.so.0 -> libmali.so.0.32.0
-rwxrwx---    1 root     root      49377264 Feb  2  2026 /usr/lib64/libmali.so.0.32.0
lrwxrwxrwx    1 root     root            16 Nov  8  2025 /usr/lib64/libopus.so -> libopus.so.0.8.0
lrwxrwxrwx    1 root     root            16 Nov  8  2025 /usr/lib64/libopus.so.0 -> libopus.so.0.8.0
-rwxrwx---    1 root     root        296656 Feb  2  2026 /usr/lib64/libopus.so.0.8.0
-rwxrwx---    1 root     root         83584 Feb  2  2026 /usr/lib64/libsbm.so
-rwxrwx---    1 root     root         67336 Feb  2  2026 /usr/lib64/libvdecoder.so
-rwxrwx---    1 root     root         30864 Feb  2  2026 /usr/lib64/libvideoengine.so
(no matching libs)
=== /usr/trimui/lib ===
(no matching libs)
--- nested vendor/system shared libs ---
/usr/lib/alsa-lib/libasound_module_conf_pulse.so
/usr/lib/alsa-lib/libasound_module_ctl_arcam_av.so
/usr/lib/alsa-lib/libasound_module_ctl_bluealsa.so
/usr/lib/alsa-lib/libasound_module_ctl_oss.so
/usr/lib/alsa-lib/libasound_module_ctl_pulse.so
/usr/lib/alsa-lib/libasound_module_pcm_bluealsa.so
/usr/lib/alsa-lib/libasound_module_pcm_oss.so
/usr/lib/alsa-lib/libasound_module_pcm_pulse.so
/usr/lib/alsa-lib/libasound_module_pcm_upmix.so
/usr/lib/alsa-lib/libasound_module_pcm_vdownmix.so
/usr/lib/libEGL.so
/usr/lib/libEGL.so.1
/usr/lib/libEGL.so.1.4.0
/usr/lib/libGLESv1_CM.so
/usr/lib/libGLESv1_CM.so.1
/usr/lib/libGLESv1_CM.so.1.1.0
/usr/lib/libGLESv2.so
/usr/lib/libGLESv2.so.2
/usr/lib/libGLESv2.so.2.1.0
/usr/lib/libMemAdapter.so
/usr/lib/libOmxVdec.so
/usr/lib/libSDL-1.2.so.0
/usr/lib/libSDL-1.2.so.0.11.4
/usr/lib/libSDL.so
/usr/lib/libSDL2-2.0.so.0
/usr/lib/libSDL2-2.0.so.0.3200.6
/usr/lib/libSDL2.so
/usr/lib/libSDL2_gfx-1.0.so.0
/usr/lib/libSDL2_gfx-1.0.so.0.0.2
/usr/lib/libSDL2_gfx.so
/usr/lib/libSDL2_image-2.0.so.0
/usr/lib/libSDL2_image-2.0.so.0.2.3
/usr/lib/libSDL2_image.so
/usr/lib/libSDL2_mixer-2.0.so.0
/usr/lib/libSDL2_mixer-2.0.so.0.2.2
/usr/lib/libSDL2_mixer.so
/usr/lib/libSDL2_net-2.0.so.0
/usr/lib/libSDL2_net-2.0.so.0.0.1
/usr/lib/libSDL2_net.so
/usr/lib/libSDL2_ttf-2.0.so.0
/usr/lib/libSDL2_ttf-2.0.so.0.18.0
/usr/lib/libSDL2_ttf.so
/usr/lib/libSDL_gfx.so
/usr/lib/libSDL_gfx.so.13
/usr/lib/libSDL_gfx.so.13.9.1
/usr/lib/libSDL_image-1.2.so.0
/usr/lib/libSDL_image-1.2.so.0.8.5
/usr/lib/libSDL_image.so
/usr/lib/libSDL_mixer-1.2.so.0
/usr/lib/libSDL_mixer-1.2.so.0.12.1
/usr/lib/libSDL_mixer.so
/usr/lib/libSDL_net-1.2.so.0
/usr/lib/libSDL_net-1.2.so.0.8.1
/usr/lib/libSDL_net.so
/usr/lib/libSDL_ttf-2.0.so.0
/usr/lib/libSDL_ttf-2.0.so.0.10.2
/usr/lib/libSDL_ttf.so
/usr/lib/libVE.so
/usr/lib/libasound.so
/usr/lib/libasound.so.2
/usr/lib/libasound.so.2.0.0
/usr/lib/libavcodec.so
/usr/lib/libavcodec.so.60
/usr/lib/libavcodec.so.60.31.102
/usr/lib/libaw_opusdec.so
/usr/lib/libaw_wavdec.so
/usr/lib/libaw_wvdec.so
/usr/lib/libcdc_base.so
/usr/lib/libcedare.so
/usr/lib/libcedarse.so
/usr/lib/libdrm.so
/usr/lib/libdrm.so.2
/usr/lib/libdrm.so.2.4.0
/usr/lib/libdrm_util.so
/usr/lib/libfaad_drm.so
/usr/lib/libfaad_drm.so.2
/usr/lib/libfaad_drm.so.2.0.0
/usr/lib/libfbm.so
/usr/lib/libgbm.so
/usr/lib/libgbm.so.1
/usr/lib/libgbm.so.1.0.0
/usr/lib/libmali.so
/usr/lib/libmali.so.0
/usr/lib/libmali.so.0.32.0
/usr/lib/libopus.so
/usr/lib/libopus.so.0
/usr/lib/libopus.so.0.8.0
/usr/lib/libpulse-mainloop-glib.so
/usr/lib/libpulse-mainloop-glib.so.0
/usr/lib/libpulse-mainloop-glib.so.0.0.6
/usr/lib/libpulse-simple.so
/usr/lib/libpulse-simple.so.0
/usr/lib/libpulse-simple.so.0.1.1
/usr/lib/libpulse.so
/usr/lib/libpulse.so.0
/usr/lib/libpulse.so.0.23.0
/usr/lib/libsbm.so
/usr/lib/libvdecoder.so
/usr/lib/libvenc_base.so
/usr/lib/libvenc_common.so
/usr/lib/libvenc_h264.so
/usr/lib/libvenc_h265.so
/usr/lib/libvenc_jpeg.so
/usr/lib/libvencoder.so
/usr/lib/libvideoengine.so
/usr/lib/libwayland-egl.so
/usr/lib/libwayland-egl.so.1
/usr/lib/libwayland-egl.so.1.0.0
/usr/lib/pulse-14.2/modules/libalsa-util.so
/usr/lib/pulse-14.2/modules/libavahi-wrap.so
/usr/lib/pulse-14.2/modules/libbluez5-util.so
/usr/lib/pulse-14.2/modules/libcli.so
/usr/lib/pulse-14.2/modules/liboss-util.so
/usr/lib/pulse-14.2/modules/libprotocol-cli.so
/usr/lib/pulse-14.2/modules/libprotocol-esound.so
/usr/lib/pulse-14.2/modules/libprotocol-http.so
/usr/lib/pulse-14.2/modules/libprotocol-native.so
/usr/lib/pulse-14.2/modules/libprotocol-simple.so
/usr/lib/pulse-14.2/modules/libraop.so
/usr/lib/pulse-14.2/modules/librtp.so
/usr/lib/pulseaudio/libpulsecommon-14.2.so
/usr/lib/pulseaudio/libpulsecore-14.2.so
/usr/lib/pulseaudio/libpulsedsp.so
/usr/trimui/apps/player/libSDL2-2.0.so.0
--- SDL2 version & drivers ---
(sdl2-config not present)
=== drivers in /usr/lib/libSDL2-2.0.so.0.3200.6 ===
KMSDRM
SDL_VIDEODRIVER
dummy
offscreen
```

## 3. CedarC Shared Library Symbols & ABI

```text
(readelf not available on target)
=== /usr/lib/libMemAdapter.so ===
(nm not available on target)
=== /usr/lib/libVE.so ===
(nm not available on target)
=== /usr/lib/libcdc_base.so ===
(nm not available on target)
=== /usr/lib/libcedare.so ===
(nm not available on target)
=== /usr/lib/libcedarse.so ===
(nm not available on target)
=== /usr/lib/libsbm.so ===
(nm not available on target)
=== /usr/lib/libvdecoder.so ===
(nm not available on target)
=== /usr/lib/libvideoengine.so ===
(nm not available on target)
```

## 4. GPU, Video, DRM, DMA-BUF & Kernel Drivers

```text
ls: /dev/disp*: No such file or directory
ls: /dev/ion: No such file or directory
ls: /dev/video*: No such file or directory
ls: /dev/media*: No such file or directory
crw-rw----    1 root     root      511,   0 Mar 30  1970 /dev/cedar_dev
crw-rw----    1 root     root       29,   0 Mar 30  1970 /dev/fb0
crw-rw----    1 root     root       10, 122 Mar 30  1970 /dev/mali0

/dev/dma_heap:
total 0
drwxr-xr-x    2 root     root            80 Jan  1  1970 .
drwxr-xr-x   13 root     root          3800 Dec 14 19:31 ..
crw-rw----    1 root     root      252,   1 Mar 30  1970 reserved
crw-rw----    1 root     root      252,   0 Mar 30  1970 system

/dev/dri:
total 0
drwxr-xr-x    3 root     root            80 Mar 30  1970 .
drwxr-xr-x   13 root     root          3800 Dec 14 19:31 ..
drwxr-xr-x    2 root     root            60 Mar 30  1970 by-path
crw-rw----    1 root     root      226,   0 Dec 14 19:26 card0
--- /sys/class/graphics/fb0 ---
fb0/virtual_size: 1280,1440 
fb0/modes: U:1280x720p-0 
fb0/bits_per_pixel: 32 
--- /sys/class/video4linux ---
--- /sys/class/drm modes ---
/sys/class/drm/card0-DP-1/modes: 
/sys/class/drm/card0-DSI-1/modes: 1280x720 720x1280 
/sys/class/drm/card0-Writeback-1/modes: 
--- lsmod / /proc/modules ---
Module                  Size  Used by    Tainted: G  
aic8800_btlpm          20480  0 
aic8800_fdrv          315392  0 
aic8800_bsp            81920  1 aic8800_fdrv
mali_kbase            753664  4 
--- dmesg (filtered) ---
[    0.000000] Linux version 5.15.147 (TRIMUIDEV@NUC) (aarch64-none-linux-gnu-gcc (GNU Toolchain for the A-profile Architecture 10.3-2021.07 (arm-10.29)) 10.3.1 20210621, GNU ld (GNU Toolchain for the A-profile Architecture 10.3-2021.07 (arm-10.29)) 2.36.1.20210621) #82 SMP PREEMPT Mon Feb 2 14:12:03 CST 2026
[    0.000000] earlycon: uart8250 at MMIO32 0x0000000002500000 (options '')
[    0.000000]   DMA      [mem 0x0000000040000000-0x000000007fffffff]
[    0.000000]   DMA32    empty
[    0.000000] psci: Using standard PSCI v0.2 function IDs
[    0.000000] psci: SMC Calling Convention v1.2
[    0.000000] Kernel command line: earlycon=uart8250,mmio32,0x02500000 clk_ignore_unused initcall_debug=0 console=ttyAS0,115200 loglevel=0 root=/dev/mmcblk0p4 init=/init partitions=boot-resource@mmcblk0p1:env@mmcblk0p2:boot@mmcblk0p3:rootfs@mmcblk0p4:boot@mmcblk0p5:UDISK@mmcblk0p6 cma=128M snum=20c7423002450821d9a mac_addr= wifi_mac= bt_mac= selinux=0 specialstr= gpt=1 pd_ignore_unused=1 slub_debug=UFPZ androidboot.mode=normal androidboot.serialno=20c7423002450821d9a androidboot.hardware=sun55iw3p1 boot_type=2 androidboot.boot_type=2 androidboot.secure_os_exist=0 androidboot.trustchain=false androidboot.drmkey=false gpt=1 uboot_message=2018.07(12/14/2025-18:37:18) mbr_offset=1032192 bootreason=button androidboot.dramfreq=1200 androidboot.dramsize=1024 uboot_backup=ubootA lcd=er68576 pcb_type=0 
[    0.000000] Unknown kernel command line parameters "partitions=boot-resource@mmcblk0p1:env@mmcblk0p2:boot@mmcblk0p3:rootfs@mmcblk0p4:boot@mmcblk0p5:UDISK@mmcblk0p6 snum=20c7423002450821d9a mac_addr= wifi_mac= bt_mac= selinux=0 specialstr= boot_type=2 uboot_message=2018.07(12/14/2025-18:37:18) mbr_offset=1032192 bootreason=button uboot_backup=ubootA", will be passed to user space.
[    0.000000] mem auto-init: stack:off, heap alloc:off, heap free:off
[    0.000000] rcu: Preemptible hierarchical RCU implementation.
[    0.000000] GICv3: CPU0: found redistributor 0 region 0:0x0000000003460000
[    0.000000] sched_clock: 56 bits at 24MHz, resolution 41ns, wraps every 4398046511097ns
[    0.005427] rcu: Hierarchical SRCU implementation.
[    0.008194] GICv3: CPU1: found redistributor 100 region 0:0x0000000003480000
[    0.009088] GICv3: CPU2: found redistributor 200 region 0:0x00000000034a0000
[    0.009904] GICv3: CPU3: found redistributor 300 region 0:0x00000000034c0000
[    0.010730] GICv3: CPU4: found redistributor 400 region 0:0x00000000034e0000
[    0.011515] GICv3: CPU5: found redistributor 500 region 0:0x0000000003500000
[    0.012368] GICv3: CPU6: found redistributor 600 region 0:0x0000000003520000
[    0.013186] GICv3: CPU7: found redistributor 700 region 0:0x0000000003540000
[    0.013321] CPU features: detected: Common not Private translations
[    0.013325] CPU features: detected: CRC32 instructions
[    0.013334] CPU features: detected: LSE atomic instructions
[    0.013341] CPU features: detected: RAS Extension Support
[    0.136633] DMA: preallocated 128 KiB GFP_KERNEL pool for atomic allocations
[    0.136837] DMA: preallocated 128 KiB GFP_KERNEL|GFP_DMA pool for atomic allocations
[    0.137019] DMA: preallocated 128 KiB GFP_KERNEL|GFP_DMA32 pool for atomic allocations
[    0.165121] AW BSP version: UNKNOWN, 2026-02-02 14:11:57
[    0.165326] sunxi:ccu-ng:[INFO]: sunxi ccu common driver version: 1.2.4
[    0.201144] platform 5720000.drm_edp: Fixing up cyclic dependency with 5504000.tcon3
[    0.209016] sunxi:pin:[INFO]: sunxi pinctrl core driver version: 1.4.8
[    0.290665] iommu: DMA domain TLB invalidation policy: strict mode 
[    0.293337] videodev: Linux video capture interface: v2.00
[    0.300216] sun6i-dma 3002000.dma-controller: sunxi dma probed, driver version: 1.2.6
[    0.308259] sun6i-dma 7121000.dma1-controller: sunxi dma probed, driver version: 1.2.6
[    0.315956] Bluetooth: HCI device and connection manager initialized
[    0.428667] sunxi_usb_udc 4100000.udc-controller: sunxi:sunxi_usb_udc UDC Inner DMA Feature - wordaddr: -1, extend: disabled
[    0.461204] squashfs: version 4.0 (2009/01/31) Phillip Lougher
[    0.461979] ntfs3: Read-only LZX/Xpress compression included
[    0.462331] fuse: init (API version 7.34)
[    0.508080] Block layer SCSI generic (bsg) driver version 0.4 loaded (major 245)
[    0.515477] reg-virt-consumer reg-virt-consumer.0.auto: DMA mask not set
[    0.516050] reg-virt-consumer reg-virt-consumer.1.auto: DMA mask not set
[    0.516459] reg-virt-consumer reg-virt-consumer.2.auto: DMA mask not set
[    0.516867] reg-virt-consumer reg-virt-consumer.3.auto: DMA mask not set
[    0.517269] reg-virt-consumer reg-virt-consumer.4.auto: DMA mask not set
[    0.517783] reg-virt-consumer reg-virt-consumer.5.auto: DMA mask not set
[    0.518199] reg-virt-consumer reg-virt-consumer.6.auto: DMA mask not set
[    0.518746] reg-virt-consumer reg-virt-consumer.7.auto: DMA mask not set
[    0.519165] reg-virt-consumer reg-virt-consumer.8.auto: DMA mask not set
[    0.519594] reg-virt-consumer reg-virt-consumer.9.auto: DMA mask not set
[    0.520013] reg-virt-consumer reg-virt-consumer.10.auto: DMA mask not set
[    0.520416] reg-virt-consumer reg-virt-consumer.11.auto: DMA mask not set
[    0.520826] reg-virt-consumer reg-virt-consumer.12.auto: DMA mask not set
[    0.521219] reg-virt-consumer reg-virt-consumer.13.auto: DMA mask not set
[    0.521652] reg-virt-consumer reg-virt-consumer.14.auto: DMA mask not set
[    0.522057] reg-virt-consumer reg-virt-consumer.15.auto: DMA mask not set
[    0.522508] reg-virt-consumer reg-virt-consumer.16.auto: DMA mask not set
[    0.523064] reg-virt-consumer reg-virt-consumer.17.auto: DMA mask not set
[    0.523491] reg-virt-consumer reg-virt-consumer.18.auto: DMA mask not set
[    0.523914] reg-virt-consumer reg-virt-consumer.19.auto: DMA mask not set
[    0.524420] reg-virt-consumer reg-virt-consumer.20.auto: DMA mask not set
[    0.524917] reg-virt-consumer reg-virt-consumer.21.auto: DMA mask not set
[    0.525345] reg-virt-consumer reg-virt-consumer.22.auto: DMA mask not set
[    0.608433] usbcore: registered new interface driver option
[    0.635247] usbcore: registered new interface driver uvcvideo
[    0.647308] usbcore: registered new interface driver snd-usb-audio
[    0.647445] usbcore: registered new interface driver snd-ua101
[    0.647590] usbcore: registered new interface driver snd-usb-caiaq
[    0.647717] usbcore: registered new interface driver snd-usb-hiface
[    0.647810] usbcore: registered new interface driver snd_usb_pod
[    0.647899] usbcore: registered new interface driver snd_usb_podhd
[    0.648003] usbcore: registered new interface driver snd_usb_toneport
[    0.668199] mmc0: CQHCI version 0.00
[    0.757311] [drm] [DSI-PANEL] panel_dsi_init start
[    0.757628] [drm] [DSI-PANEL] dsi driver regsiter finsh
[    0.758260] [drm] [TCON_TOP]sunxi_tcon_top_probe start
[    0.758801] sunxi-display-engine 5000000.de: Adding to iommu group 0
[    0.759324] [drm] de use no display sys
[    0.760706] sunxi-display-engine 5000000.de: register iommu fault callback for sunxi-drm, master=5
[    0.762002] [drm] [PHY] sunxi_dsi_combophy_probe start
[    0.762895] [drm] [PHY]sunxi_dsi_combophy_probe finish
[    0.764519] [drm] [DSI] sunxi_drm_dsi_probe start
[    0.764925] [drm] Loading esd watchdog module...
[    0.764998] [drm] TE GPIO not configured
[    0.765002] [drm:sunxi_drm_dsi_probe] *ERROR* Failed to request TE IRQ
[    0.765709] [drm] [DSI]sunxi_drm_dsi_probe ok
[    0.768164] [drm] [TCON] sunxi_tcon_probe start
[    0.768220] [drm] [SUNXI-TCON] sunxi_tcon_of_get_id 1
[    0.768487] [drm] [TCON] sunxi_tcon_probe ret = 0
[    0.769006] [drm] [TCON] sunxi_tcon_probe start
[    0.769025] [drm] [SUNXI-TCON] sunxi_tcon_of_get_id 3
[    0.769236] [drm] [TCON] sunxi_tcon_probe ret = 0
[    0.770054] [drm] sunxi_drm_platform_probe start
[    0.770061] [drm] sunxi_drm_match_add start
[    0.773031] [drm] sunxi_drm_match_add finish
[    0.780746] sunxi:sunxi_mmc_host-4022000.sdmmc:[ERR]: avoid to switch power_off_notification to POWERED_ON(0x01)
[    0.780764] sunxi:sunxi_mmc_host-4022000.sdmmc:[ERR]: avoid to switch power_off_notification to POWERED_ON(0x01)
[    0.780769] sunxi:sunxi_mmc_host-4022000.sdmmc:[ERR]: avoid to switch power_off_notification to POWERED_ON(0x01)
[    0.780774] sunxi:sunxi_mmc_host-4022000.sdmmc:[ERR]: avoid to switch power_off_notification to POWERED_ON(0x01)
[    0.786367] inno-combphy 4f00000.phy: Sub System Version: 0x10000
[    0.855719] xhci-hcd xhci-hcd.24.auto: hcc params 0x0110ffc4 hci version 0x110 quirks 0x0000000000010010
[    0.863081] function=startup=========LINE=1025. 
[    0.868437] axp2101-pek axp2101-pek.0: DMA mask not set
[    0.873309] axp2202-usb-power-supply axp2202-usb-power-supply.0: DMA mask not set
[    0.882534] axp2202-bat-power-supply axp2202-bat-power-supply.0: DMA mask not set
[    0.927228] sunxi-rfkill soc@3000000:rfkill: module version: v1.1.4
[    0.927820] sunxi-rfkill soc@3000000:rfkill: wlan_busnum (1)
[    0.928023] sunxi-rfkill soc@3000000:rfkill: wlan power[0] (axp2202-aldo3) voltage: 3300mV
[    0.928205] sunxi-rfkill soc@3000000:rfkill: wlan power[1] (axp2202-bldo1) voltage: 1800mV
[    0.928381] sunxi-rfkill soc@3000000:rfkill: wlan power[2] (axp2202-bldo2) voltage: 1800mV
[    0.928417] sunxi-rfkill soc@3000000:rfkill: wlan_regon gpio=385 assert=1
[    0.928459] sunxi-rfkill soc@3000000:rfkill: wlan_hostwake gpio=384 assert=1
[    0.928480] sunxi-rfkill soc@3000000:rfkill: wlan power boot-on: 0, always-on: 0
[    0.929654] [ADDR_MGT] addr_mgt_probe: module version: v1.0.11
[    0.936917] Bluetooth: BNEP (Ethernet Emulation) ver 1.3
[    0.936931] Bluetooth: HIDP (Human Interface Emulation) ver 1.2
[    0.962895] [FTS_TS/I]fts_get_dt_coords:display x(0 720) y(0 1280)
[    1.175986] [FTS_TS/I]fts_get_ic_information:chip id read invalid, read:0x0000
[    1.264280] [FTS_TS/I]fts_get_ic_information:chip id read invalid, read:0x0000
[    1.351969] [FTS_TS/I]fts_get_ic_information:chip id read invalid, read:0x0000
[    1.439971] [FTS_TS/I]fts_get_ic_information:chip id read invalid, read:0x0000
[    1.528410] [FTS_TS/I]fts_get_ic_information:chip id read invalid, read:0x0000
[    1.615879] [FTS_TS/I]fts_get_ic_information:chip id read invalid, read:0x0000
[    1.704200] [FTS_TS/I]fts_get_ic_information:chip id read invalid, read:0x0000
[    1.790472] [FTS_TS/I]fts_get_ic_information:fw is invalid, need read boot id
[    1.791279] [FTS_TS/E]fts_get_ic_information:read boot id fail
[    1.791959] [FTS_TS/E]fts_get_ic_information:read boot id fail
[    1.808178] [FTS_TS/E]fts_get_ic_information:read boot id fail
[    1.808181] [FTS_TS/I]fts_get_ic_information:get ic information, chip id = 0x0000(cid type=0x0)
[    1.819179] I2C functionality : OK...
[    1.820388] [drm] [DSI-PANEL] panel_dsi_probe start
[    1.820676] [drm] reset-on-sequence property not found
[    1.821440] [drm] [DSI]sunxi_drm_dsi_host_attach start
[    1.821457] [drm] sunxi_drm_bind start
[    1.822174] [drm] [TCON_TOP]sunxi_tcon_top_bind start
[    1.822368] sunxi-drm soc@3000000:sunxi-drm: bound 5500000.vo0 (ops sunxi_tcon_top_component_ops)
[    1.822415] [drm] [SUNXI-DE] sunxi_de_bind start
[    1.822477] sunxi-drm soc@3000000:sunxi-drm: Adding to iommu group 0
[    1.822869] [drm] sunxi_de_bind crtc init for de 0 ok
[    1.822990] [drm] sunxi_de_bind crtc init for de 1 ok
[    1.823613] sunxi-drm soc@3000000:sunxi-drm: bound 5000000.de (ops sunxi_de_component_ops)
[    1.823639] sunxi-drm soc@3000000:sunxi-drm: bound 5509000.phy (ops sunxi_cphy_component_ops)
[    1.823651] [drm] [DSI]sunxi_drm_dsi_bind start
[    1.823762] [drm] [SUNXI-TCON] sunxi_tcon_of_get_id 1
[    1.823815] sunxi-drm soc@3000000:sunxi-drm: bound 5508000.dsi1 (ops sunxi_drm_dsi_component_ops)
[    1.824423] [drm] edp's dp-phy not setting, maybe not used!
[    1.824433] [drm] edp's aux-phy not setting, maybe not used!
[    1.824441] [drm] edp's combo-phy not setting, maybe not used!
[    1.824444] [drm] sink extcon is not setting, maybe not used!
```

## 5. Input, Audio, Wi-Fi & Battery

```text
--- /proc/bus/input/devices ---
I: Bus=0019 Vendor=0001 Product=0001 Version=0100
N: Name="sunxi-keyboard"
P: Phys=sunxikbd/input0
S: Sysfs=/devices/platform/soc@3000000/2009800.lradc/input/input0
U: Uniq=
H: Handlers=kbd event0 
B: PROP=0
B: EV=3
B: KEY=100000000000 c000000000000 0

I: Bus=0019 Vendor=0000 Product=0000 Version=0000
N: Name="pwm-vibrator"
P: Phys=
S: Sysfs=/devices/platform/soc@3000000/soc@3000000:pwm_vibrator/input/input1
U: Uniq=
H: Handlers=event1 
B: PROP=0
B: EV=200001
B: FF=107030000 0

I: Bus=0000 Vendor=0000 Product=0000 Version=0000
N: Name="axp2202-pek"
P: Phys=m1kbd/input2
S: Sysfs=/devices/platform/soc@3000000/7081400.s_twi0/i2c-6/6-0034/axp2101-pek.0/input/input2
U: Uniq=
H: Handlers=kbd event2 
B: PROP=0
B: EV=100003
B: KEY=10000000000000 0

I: Bus=0000 Vendor=0000 Product=0000 Version=0000
N: Name="audiocodec Headphones"
P: Phys=ALSA
S: Sysfs=/devices/platform/soc@3000000/soc@3000000:codec_mach/sound/card0/input3
U: Uniq=
H: Handlers=kbd event3 
B: PROP=0
B: EV=23
B: KEY=40 0 0 0 0 0 400000000 0 c000000000000 0
B: SW=14

I: Bus=0003 Vendor=045e Product=028e Version=0114
N: Name="TRIMUI Player1"
P: Phys=
S: Sysfs=/devices/virtual/input/input4
U: Uniq=
H: Handlers=js0 event4 
B: PROP=0
B: EV=20002b
B: KEY=7cdb000000000000 0 0 0 0
B: ABS=3003f
B: FF=107030000 0
B: SW=2

--- aplay -l ---
**** List of PLAYBACK Hardware Devices ****
card 0: audiocodec [audiocodec], device 0: sunxi-snd-plat-aaudio-sunxi-snd-codec 7110000.codec-0 []
  Subdevices: 0/1
  Subdevice #0: subdevice #0
--- audio daemons ---
(none running)
--- wlan0 power_save ---
Power save: on
--- /sys/class/power_supply ---
/sys/class/power_supply/axp2202-battery: capacity=83 status=Discharging
/sys/class/power_supply/axp2202-usb: capacity=n/a status=n/a
```

## 6. PortMaster & Stock App Paths

```text
MISSING: /userdata/system/.local/share/PortMaster
MISSING: /userdata/roms/ports
MISSING: /mnt/SDCARD/Data/.local/share/PortMaster
MISSING: /mnt/SDCARD/Apps
EXISTS: /usr/trimui/apps
total 40
drwxrwx---   10 root     root          4096 Nov  8  2025 .
drwxr-xr-x    8 root     root          4096 Feb  2  2026 ..
drwxr-xr-x    4 root     root          4096 Feb  2  2026 bookreader
drwxrwx---    3 root     root          4096 Feb  2  2026 fn_editor
drwxr-xr-x    4 root     root          4096 Feb  2  2026 moonlight
drwxr-xr-x    4 root     root          4096 Feb  2  2026 musicplayer
drwxr-xr-x    4 root     root          4096 Feb  2  2026 photoviewer
drwxr-xr-x    4 root     root          4096 Feb  2  2026 player
drwxr-xr-x    2 root     root          4096 Nov 20  2025 usb_storage
drwxrwx---    3 root     root          4096 Feb  2  2026 zformatter_fat32
EXISTS: /usr/trimui/bin
total 18448
drwxr-xr-x    2 root     root          4096 Feb  2  2026 .
drwxr-xr-x    8 root     root          4096 Feb  2  2026 ..
-rwxr-xr-x    1 root     root       2918920 Feb  2  2026 MainUI
-rwxr-xr-x    1 root     root         67568 Feb  2  2026 hardwareservice
-rwxr-xr-x    1 root     root           668 Feb  1  2026 init_lang.sh
-rwxr-xr-x    1 root     root           599 Feb  1  2026 init_leds.sh
-rwxr-xr-x    1 root     root         84624 Feb  2  2026 keymon
-rwxr-xr-x    1 root     root           268 Feb  1  2026 kill_apps.sh
-rwxr-xr-x    1 root     root           880 Feb  1  2026 low_battery_led.sh
-rwxrwx---    1 root     root      14922328 Feb  2  2026 mplayer
-rwxr-xr-x    1 root     root        100336 Feb  2  2026 musicserver
-rwxr-xr-x    1 root     root        100920 Feb  2  2026 pic2fb
-rwxr-xr-x    1 root     root        105016 Feb  2  2026 pic2fb_drm
-rwxr-xr-x    1 root     root            61 Feb  1  2026 poweroff.sh
-rwxr-xr-x    1 root     root           921 Feb  1  2026 preload.sh
-rwxr-xr-x    1 root     root          1229 Feb  1  2026 premainui.sh
-rwxr-xr-x    1 root     root         10133 Feb  1  2026 runtrimui.sh
-rwxr-xr-x    1 root     root           151 Feb  1  2026 scene.sh
-rwxrwx---    1 root     root         14120 Feb  2  2026 sdl2display
MISSING: /opt/system/Tools/PortMaster
MISSING: /opt/tools/PortMaster
MISSING: /roms/ports/PortMaster
--- Sample Stock Apps (/mnt/SDCARD/Apps/*) ---
(no apps found under /mnt/SDCARD/Apps)
```

## 7. Supplemental Findings (Host ELF & Stock OS Inspection)

* **Dynamic linker / `glibc`:** `ldd (GNU) 2.33`, `/lib/libc-2.33.so`, `/lib/ld-linux-aarch64.so.1` (highest versioned symbol `GLIBC_2.33`). Current `build.sh trimui` target (`OPENNOW_GLIBC=2.31`) is binary-compatible with Stock OS (`2.33`), and `2.33` is also safe if targeting Stock OS specifically.
* **GPU & EGL/GLES (`Mali-G57`):**
  * Kernel driver: `mali_kbase` (`1800000.gpu`, Kernel DDK `r42p0-01eac0`, GPU ID `0x1 arch 9.0.9 r0p1`, `/dev/mali0`).
  * Userspace driver: `/usr/lib/libmali.so.0.32.0` (`r32p0-01eac1`, 49 MB); `/usr/lib/libEGL.so.1.4.0`, `/usr/lib/libGLESv2.so.2.1.0`, and `/usr/lib/libgbm.so.1.0.0` are 5.8 KB shims linked against `libmali.so.0`.
  * Verified EGL/GL extension strings in `libmali.so.0.32.0`: `EGL_KHR_image`, `EGL_KHR_image_base`, `EGL_EXT_image_dma_buf_import`, `EGL_EXT_image_dma_buf_import_modifiers`, `EGL_EXT_yuv_surface`, `GL_OES_EGL_image_external`, `GL_OES_EGL_image_external_essl3`.
* **DRM / Display & Rotation:**
  * `/dev/dri/card0` (`sunxi-drm`, `card0-DSI-1` modes: `1280x720 720x1280`), `/dev/fb0` (`1280,1440` 32bpp).
  * Current `/sys/class/drm/card0-DSI-1` state: `status=connected`, `enabled=enabled`, `rotate=1`, `force_rotate=0`.
  * System `/usr/lib/libSDL2-2.0.so.0.3200.6` (SDL 2.32.6) is compiled with `KMSDRM`, `offscreen`, and `dummy` video drivers (no X11/Wayland).
* **CedarX Hardware Video Decoder (`1c0e000.ve`):**
  * Kernel driver: `sunxi-cedar` (`sunxi cedar version 1.1`, IOMMU group 0, `/dev/cedar_dev` + `/dev/dma_heap/{system,reserved}`). **No `/dev/video*` V4L2 M2M decoder nodes exist on Stock OS.**
  * Userspace CedarC libraries in `/usr/lib`: `libvdecoder.so`, `libvideoengine.so`, `libcdc_base.so`, `libsbm.so`, `libfbm.so`, `libVE.so`, `libMemAdapter.so` (stripped, no DWARF debug sections).
  * `libvdecoder.so` exports `CreateVideoDecoder`, `InitializeVideoDecoder`, `DestroyVideoDecoder`, `ResetVideoDecoder`, `RequestVideoStreamBuffer`, `SubmitVideoStreamData`, `FlushSbmData`, `DecodeVideoStream`, `RequestPicture`, `ReturnPicture`, `GetVideoStreamInfo`, `GetVideoFbmBufInfo`, `SetVideoFbmBufAddress`, `SetVideoFbmBufRelease`.
  * `libcdc_base.so` exports `SemTimedWait` (confirming `SemTimedWait` symbol exists for latency interpose checks in `tools/cedar-probe`).
* **Audio & FFmpeg:**
  * `/usr/lib/libopus.so.0` (`libopus.so.0.8.0`), `/usr/lib/libasound.so.2.0.0`, `/usr/lib/libpulse.so.0.23.0` (no PulseAudio/PipeWire daemon running; ALSA `card 0: audiocodec` active), and `/usr/lib/libavcodec.so.60.31.102` are preinstalled.
* **Stock OS App & Input Layout:**
  * Stock OS runs `MainUI` from `/usr/trimui/bin` (`LD_LIBRARY_PATH=/usr/trimui/lib`, `HOME=/mnt/UDISK`) alongside `trimui_inputd`, `trimui_scened`, `trimui_osdd`, `keymon`.
  * Controller `/dev/input/event4` (`js0`) reports as `"TRIMUI Player1"` (`Bus=0003 Vendor=045e Product=028e Version=0114`, Xbox 360 USB VID/PID).
  * Built-in apps live in `/usr/trimui/apps/<App>/` (`config.json` + `launch.sh` writing `1` to `/tmp/stay_awake`); user data/UDISK partition has `/mnt/UDISK/Apps/` (empty by default), and `/mnt/sdcard` exists as SD mountpoint (no SD card currently mounted).

## 8. `sunxi-drm` Overlay & Power Probe (2026-12-16)

* **CRTC & Planes (`modetest -M sunxi-drm`):**
  * Active CRTC `100` on `DSI-1` (`1280×720@60` preferred mode).
  * Primary plane `93` (`type: Primary`, `1280×720`, `zpos` range `0..4`, `rotation` bitmask).
  * Overlay plane `101` (`type: Overlay`, `possible_crtcs=0x1`, formats include `NV12`, `NV21`, `YU12`, `P010`, mutable `zpos` range `0..4`, `alpha`, `pixel blend mode`, signed-range `COLOR_SPACE`/`COLOR_RANGE`/`EOTF`).
  * Overlay planes `113` and `119` (`1280×720`, RGB/AR24 formats only).
  * Kernel `/proc/kallsyms` includes `drm_g2d_rot_blit_format_270` / `drm_g2d_rot_blit_270`; `sunxi-drm` handles `rotate=1` internally so overlay planes accept landscape `1280×720` coordinates directly.
* **Live `dma_heap` → `sunxi-drm` NV12 Import & Tier 3 Overlay Test:**
  * Allocated `1280×720` NV12 (`1,382,400` bytes) from `/dev/dma_heap/system` → `drmPrimeFDToHandle` (`rc=0`, `handle=1`) → `drmModeAddFB2(NV12 1280x720)` (`rc=0`, `fb_id=168`).
  * Live 720p60 stream on Plane `101` (`FB_ID=169`) ran at `60 fps` and idled Mali-G57 at `150 MHz`, but `sunxi-drm`'s `card0-DSI-1/rotate=1` kernel G2D path does not rotate/stride-match `NV12` overlay buffers cleanly (rotated image + scanlines, clearing immediately when suspended back to Mali GLES on Plane `93`; Stock `/usr/trimui/apps/player/launch.sh` also notes `#sunxi cedrax support 720x1280 only.`). Consequently `drm_scanout.rs` automatically skips direct scanout when a connected DRM connector reports `rotate != 0` unless overridden via `OPENNOW_DRM_SCANOUT=1`.
* **Wi-Fi (`aic8800_fdrv`) & Stock CPU Topology:**
  * `/sys/module/aic8800_fdrv/parameters/`: `ps_on = Y`, `ap_uapsd_on = Y`, `dpsm = N`, `listen_itv = 0`.
  * `/usr/trimui/bin/premainui.sh`: writes `rotate=1` / `force_rotate=0`, sets `ondemand` (`408–1200 MHz`), and keeps `cpu0`, `cpu1`, `cpu4` online (`cpu2`, `cpu3`, `cpu5`–`cpu7` offline).
* **A523 OPP Voltage Knees (`vf0400` bin) & Live 720p60 Telemetry:**
  * **DDR (`3120000.dmcfreq`):** available frequencies `150 / 480 / 800 / 1200 MHz` (`sunxi_actmon`, `userspace`, `performance`, `simple_ondemand`); under uncapped `sunxi_actmon`, DDR stayed at `1200 MHz` ~99% of the time (`trans_stat`: `849.8 s` at `1200 MHz` vs `4.9 s` at `800 MHz`).
  * **Cluster 0 (`policy0` / `cluster0-opp-table`, `vf0400`):** `408–936 MHz` at **`900 mV`**, `1032 MHz` at `920 mV`, `1128 MHz` at `960 mV`, `1224 MHz` at `1000 mV`, `1320 MHz` at `1050 mV`, `1416 MHz` at `1100 mV`.
  * **Cluster 1 (`policy4` / `cluster1-opp-table`, `vf0400`):** `408–1008 MHz` at **`900 mV`**, `1200 MHz` at `920 mV`, `1344 MHz` at `960 mV`, `1488 MHz` at `1000 mV`, `1584 MHz` at `1050 mV`, `1680 MHz` at `1100 mV`, `1800 MHz` at `1150 mV`, `2160 MHz` at `1280 mV`.
  * **GPU (`1800000.gpu` / `gpu-opp-table`):** `150–648 MHz` all at **`900 mV`**, `696 MHz` at `920 mV`, `744–840 MHz` at `1000 mV`, `888 MHz` at `1050 mV`.
  * **Live 720p60 CedarX + zero-copy Mali-G57 GLES baseline (prior to `800/936/1008 MHz` caps):** `41.8%` of 3 online cores, Mali-G57 idling at `150 MHz`, `opennow-handheld` `76 MB` RSS + `opennow-core` `11 MB` RSS (`664.6 MB` available), SoC thermals `51.7–52.9 °C` at `94/255` backlight.
