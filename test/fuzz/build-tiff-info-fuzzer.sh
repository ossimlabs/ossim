#!/bin/bash
#
# Builds the ossimTiffInfo fuzzer.  See README.md in this directory.
#
# ossimTiffInfo.cpp is compiled into the fuzzer with coverage and
# AddressSanitizer instrumentation; everything else comes from an existing
# libossim, which does not need to be instrumented.
#
# Usage: build-tiff-info-fuzzer.sh [output-file]
#
# Environment:
#   OSSIM_LIB_DIR   directory holding libossim (default: $OSSIM_BUILD_DIR/lib64)
#   CXX             compiler (default: c++)
#   LIBFUZZER_LIB   path to a libFuzzer static library, for compilers that have
#                   AddressSanitizer but do not ship libFuzzer (Apple clang).
#                   When unset the compiler's own -fsanitize=fuzzer is used.
#   EXTRA_CXXFLAGS  extra compiler flags, e.g. -I/opt/local/include
#
set -e

pushd "$(dirname "${BASH_SOURCE[0]}")" >/dev/null
FUZZ_DIR=$(pwd -P)
popd >/dev/null
OSSIM_SOURCE_ROOT=$( cd "$FUZZ_DIR/../.." && pwd -P )

OUTPUT=${1:-ossim-tiff-info-fuzz}
CXX=${CXX:-c++}
OSSIM_LIB_DIR=${OSSIM_LIB_DIR:-$OSSIM_BUILD_DIR/lib64}

if [ ! -d "$OSSIM_LIB_DIR" ]; then
   echo "Error: libossim directory <$OSSIM_LIB_DIR> not found. Set OSSIM_LIB_DIR."
   exit 1
fi

if [ -n "$LIBFUZZER_LIB" ]; then
   SANITIZE="-fsanitize=fuzzer-no-link,address"
else
   SANITIZE="-fsanitize=fuzzer,address"
fi

$CXX -std=c++17 -g -O1 $SANITIZE \
   -fprofile-instr-generate -fcoverage-mapping \
   -I"$OSSIM_SOURCE_ROOT/include" $EXTRA_CXXFLAGS \
   "$FUZZ_DIR/ossim-tiff-info-fuzz.cpp" \
   "$OSSIM_SOURCE_ROOT/src/support_data/ossimTiffInfo.cpp" \
   $LIBFUZZER_LIB \
   -L"$OSSIM_LIB_DIR" -lossim -Wl,-rpath,"$OSSIM_LIB_DIR" \
   -o "$OUTPUT"

echo "Built $OUTPUT"
