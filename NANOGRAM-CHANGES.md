# Changes from upstream

The nanogram branch starts at dkaraush/tlottie 59164037c284f877c75b9b791d2cdd098b4352a9
(version 1.0.7). All clients consume the same source.

- `include/tlottie.h` carries clang nullability and bounds annotations (empty
  for other compilers), which Swift importers use. ABI unchanged.
- Retain frame-walker dimensions for backends that can render without a full
  RGBA surface. Apply the base render-byte budget to the CPU color plane and
  to Alpha8 only when it requires a color fallback.
- An untouched nested surface is transparent. Allocate storage on first write
  and keep the existing compositing order for masks, mattes and gradients.
- Clip individual stroke pieces before retaining them for a later pass.
  Keep geometry and memory limits active. Compare both color and alpha frames
  when updating the renderer.
- Check the CPU, standard library and C API feature set, the single-threaded
  optimized unit suite and the CLI and browser feature boundaries after rebases.
- Keep mapping thresholds out of heap-only builds such as watchOS. Verify the arm64_32,
  arm64 and simulator watchOS static libraries with warnings as errors.
- No `expect` on the CPU renderer's own state (2026-12-30): canvas and gradient steps
  without a rasterizer or color plane draw nothing (`canvas.rs`, `gradient.rs`,
  `backend.rs`; test `fresh_fill_without_rasterizers_draws_nothing`).
- Unsafe code (2026-12-30): array-typed NEON load and store helpers, unsafe blocks
  commented under denied lints, unchecked arithmetic denied in the C API. Release
  overflow checks stay off: rendering takes 13.5% more instructions with them on an
  M4; parsing is unchanged.
- Edition 2024 (2026-12-30). `#![forbid(unsafe_code)]` in pure module files, `clippy::arithmetic_side_effects` denied
  in `composition/`, `src/bindings/slice.rs` for the (pointer, length) pairs of the C and wasm interfaces, array-typed
  SIMD loads and stores. When merging upstream, keep integer arithmetic of the readers checked.
