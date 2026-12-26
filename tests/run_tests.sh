#!/bin/sh
set -eu
cd "$(dirname "$0")/.."

export SDL_VIDEODRIVER=dummy
export SDL_AUDIODRIVER=dummy

./tests/bin/NuklearTest
echo "All tests passed"
