# Changelog

## Unreleased

- `include/tlottie.h` says which pointers may be NULL, which length bounds each
  buffer and that no buffer is kept after the call (nullability, `__sized_by`,
  `__counted_by`, `__noescape`), for Swift and clang. The ABI is unchanged and
  other compilers see the plain header.
- Keep the two mapping thresholds under the same platform checks as their callers (26b0f65).
  Verified all three watchOS targets with the CPU, no-std and C API features and warnings as errors.

- CPU rendering (87f6e63). Allocate color layers on first use and avoid retaining
  offscreen stroke pieces until the entire path is ready. Check the size of the
  CPU color plane before binding a render target or allocating a luma fallback.
- Read the authored matte source marker for validation without retaining an unused
  field. Build conversion helpers for the clients that use them. Keep coverage
  for pixel conversion and remove redundant test-only clones.
