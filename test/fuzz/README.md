# Fuzzing

Fuzz harnesses for readers that parse untrusted files. They are not part of
the normal build.

## ossim-tiff-info-fuzz

Feeds each input to `ossimTiffInfo` as if it were a tiff file: both `print`
paths, `getNumberOfIfds`, `getTileInfo` and `getStripInfo`. It does not drive
`getImageGeometry`.

### Build

Build ossim as usual first; the fuzzer links against that `libossim`. Only
`ossimTiffInfo.cpp` is recompiled, with AddressSanitizer and coverage.

With a clang that ships libFuzzer (most Linux clang packages):

    CXX=clang++ OSSIM_LIB_DIR=/path/to/build/lib64 \
       test/fuzz/build-tiff-info-fuzzer.sh /tmp/ossim-tiff-info-fuzz

Apple clang has AddressSanitizer but not libFuzzer. Point `LIBFUZZER_LIB` at a
libFuzzer static library from another LLVM, for example MacPorts:

    OSSIM_LIB_DIR=/path/to/build/lib64 EXTRA_CXXFLAGS=-I/opt/local/include \
    LIBFUZZER_LIB=/opt/local/libexec/llvm-19/lib/clang/19/lib/darwin/libclang_rt.fuzzer_osx.a \
       test/fuzz/build-tiff-info-fuzzer.sh /tmp/ossim-tiff-info-fuzz

### Run

Give it an empty directory for the corpus it builds and a directory of small,
valid GeoTIFFs as seeds (a few dozen files under about 24 kB work well):

    mkdir corpus artifacts
    ASAN_OPTIONS=detect_leaks=0:allocator_may_return_null=1:max_allocation_size_mb=1024 \
       /tmp/ossim-tiff-info-fuzz corpus /path/to/seeds \
       -max_len=32768 -max_total_time=600 -timeout=25 \
       -rss_limit_mb=0 -malloc_limit_mb=0 -artifact_prefix=artifacts/

A finding stops the run, prints an AddressSanitizer report and writes the
input that caused it to `artifacts/`. Re-run a single input by passing it as
the only argument.

Keep the corpus and artifacts out of the repository: they are generated,
deliberately malformed files.

### Coverage

    LLVM_PROFILE_FILE=cov.profraw /tmp/ossim-tiff-info-fuzz corpus -runs=0
    llvm-profdata merge -sparse cov.profraw -o cov.profdata
    llvm-cov show /tmp/ossim-tiff-info-fuzz -instr-profile=cov.profdata \
       src/support_data/ossimTiffInfo.cpp

On macOS use `xcrun llvm-profdata` and `xcrun llvm-cov`.
