#!/bin/sh
set -eu
cd "$(dirname "$0")/.."

export SDL_VIDEODRIVER=dummy
export SDL_AUDIODRIVER=dummy

./tests/bin/NuklearTest
./tests/bin/DemoSmoke
echo "All tests passed"
