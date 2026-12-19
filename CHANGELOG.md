# Changelog

## Unreleased

- CPU rendering (87f6e63). Allocate color layers on first use and avoid retaining
  offscreen stroke pieces until the entire path is ready. Check the size of the
  CPU color plane before binding a render target or allocating a luma fallback.
- Read the authored matte source marker for validation without retaining an unused
  field. Build conversion helpers for the clients that use them. Keep coverage
  for pixel conversion and remove redundant test-only clones.
