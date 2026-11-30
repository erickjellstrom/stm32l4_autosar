#!/usr/bin/env bash
# Build the firmware inside a Docker container.
#
#   docker/build.sh            configure + build into build-docker/
#   docker/build.sh clean      remove build-docker/
#   docker/build.sh shell      interactive shell inside the build container
#   docker/build.sh <cmd...>   run any command inside the container
#
# Extra CMake configure args: CMAKE_ARGS="-DCMAKE_BUILD_TYPE=Release" docker/build.sh
set -euo pipefail

IMAGE=stm32l4_autosar-build
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)   # repo root, wherever we're called from
BUILD_DIR=build-docker   # separate from build/ so host and container CMake caches never mix

# Build (or reuse from cache) the image. The build context is only docker/,
# so Docker doesn't have to send the whole repo to the daemon.
docker build -q -t "$IMAGE" "$ROOT/docker" >/dev/null

run_opts=(
    --rm                              # delete the container when it exits
    --user "$(id -u):$(id -g)"        # files created in the mount are owned by you, not root
    -v "$ROOT:$ROOT"                  # mount the repo at the SAME path as on the host, so paths
    -w "$ROOT"                        #   in the ELF debug info / compile_commands.json stay valid
)
[[ -t 0 && -t 1 ]] && run_opts+=(-it) # interactive terminal only when we have one

run() { docker run "${run_opts[@]}" "$IMAGE" "$@"; }

case "${1:-build}" in
    build)
        run bash -c "
            set -e
            cmake -S . -B $BUILD_DIR -DCMAKE_TOOLCHAIN_FILE=arm-none-eabi-toolchain.cmake ${CMAKE_ARGS:-}
            cmake --build $BUILD_DIR -j\$(nproc)
        "
        ;;
    clean)
        rm -rf "${ROOT:?}/$BUILD_DIR"
        ;;
    shell)
        run bash
        ;;
    *)
        run "$@"
        ;;
esac
