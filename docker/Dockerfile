# Build environment for stm32l4_autosar firmware.
#
# Each instruction creates an image "layer". Docker caches layers, so this
# only re-runs when this file changes.

# Base image: same Ubuntu release as the host, so compiler AND newlib
# versions match exactly (Debian trixie had an older newlib).
FROM ubuntu:26.04

# One RUN = one layer. update + install + cleanup in the same RUN keeps the
# apt cache out of the final image.
#   gcc-arm-none-eabi        cross-compiler (C + assembler + linker driver)
#   binutils-arm-none-eabi   objcopy, size, ld, ...
#   libnewlib-arm-none-eabi  embedded C library (provides nano.specs, libm)
#   cmake, make              build system
RUN apt-get update \
 && apt-get install -y --no-install-recommends \
        gcc-arm-none-eabi \
        binutils-arm-none-eabi \
        libnewlib-arm-none-eabi \
        cmake \
        make \
 && rm -rf /var/lib/apt/lists/*

# We run as the host user (see build.sh), who has no home dir in the image.
# Point HOME somewhere writable so tools that want one don't complain.
ENV HOME=/tmp
