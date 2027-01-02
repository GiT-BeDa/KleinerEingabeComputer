#!/bin/bash
# Webkonfiguration neu erzeugen und in deskhop/disk/disk.img ablegen. Wie disk/create.sh, aber im Container und ohne mount.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
docker run --rm -v "$HERE/deskhop":/d -w /d debian:trixie bash -c '
  set -e
  apt-get update -qq >/dev/null
  DEBIAN_FRONTEND=noninteractive apt-get install -y -qq --no-install-recommends python3-jinja2 dosfstools mtools >/dev/null
  (cd webconfig && python3 -B render.py)
  T=$(mktemp -d)
  dd if=/dev/zero of=$T/fat.img bs=2M count=1 status=none
  mkfs.fat -F12 -n KEC -i 0 $T/fat.img >/dev/null
  mcopy -i $T/fat.img webconfig/config.htm ::config.htm
  dd if=$T/fat.img of=disk/disk.img bs=512 count=128 status=none
  # alles, was hinter den 64 KiB liegt, fehlt im Gerät: Datei aus dem gekürzten Abbild zurücklesen
  cp disk/disk.img $T/kurz.img; truncate -s 2M $T/kurz.img
  mcopy -i $T/kurz.img ::config.htm $T/zurueck.htm
  cmp $T/zurueck.htm webconfig/config.htm
  ls -l webconfig/config.htm disk/disk.img
'
