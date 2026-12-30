# Changelog

## Unreleased

- 2026-12-30: a gradient or canvas step that finds no rasterizer or color plane draws nothing instead of stopping the
  process (c0b1a9c, eb2ca7d). It relied on two separate checks agreeing; no input is known that made them disagree.
- 2026-12-30: unsafe code, no change in output. The NEON loads and stores go through array-typed helpers (c287b1a: 33
  blocks to 7, same instruction count, 292 bytes less code). Every unsafe block says why it holds, under denied lints,
  and the crate's denied indexing and expect lints pass again on arm64 and x86-64 (9038995). The no_std build declares
  the C functions without preconditions safe (45322d2).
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
