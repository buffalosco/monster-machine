#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
cd "$(dirname "$0")/../.."
mkdir -p build/host
${CC:-cc} -O2 -std=c99 -Wall -Wextra -Werror -Iapp \
    -o build/host/coral_chord_test tests/host/coral_chord_test.c app/coral_chord.c
build/host/coral_chord_test
