#!/bin/bash
# Holt hrvach/deskhop auf dem Stand, gegen den KEC entwickelt wurde, und wendet kec.patch an.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
COMMIT=7c1e7b2
if [ -d "$HERE/deskhop" ]; then echo "firmware/deskhop existiert bereits – nichts zu tun"; exit 0; fi
git clone https://github.com/hrvach/deskhop.git "$HERE/deskhop"
git -C "$HERE/deskhop" checkout -q "$COMMIT"
git -C "$HERE/deskhop" apply "$HERE/kec.patch"
echo "Upstream $COMMIT + kec.patch bereit in firmware/deskhop"
