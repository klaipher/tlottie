//! The one way a (pointer, length) pair of a caller becomes a slice.

#![allow(unsafe_code)]

/// Whether `ptr` can be the start of `len` values: not null, aligned, and no longer than an array can be. What a
/// caller can get wrong without the pointer being dangling, refused rather than undefined.
fn fits<T>(ptr: *const T, len: usize) -> bool {
  !ptr.is_null() && ptr.is_aligned() && len <= isize::MAX as usize / core::mem::size_of::<T>().max(1)
}

/// The `len` values at `ptr`; empty for `len == 0` whatever the pointer; None where `fits` refuses.
///
/// # Safety
/// A non-null, aligned `ptr` points to `len` initialized values that nothing writes while the reference lives.
pub(super) unsafe fn slice<'a, T>(ptr: *const T, len: usize) -> Option<&'a [T]> {
  if len == 0 {
    return Some(&[]);
  }
  // SAFETY: not null, aligned and no longer than an array can be (`fits`); readable by the caller's contract.
  fits(ptr, len).then(|| unsafe { core::slice::from_raw_parts(ptr, len) })
}

/// `slice` for memory the caller lets us write. Only the C interface renders into the caller's buffers.
///
/// # Safety
/// A non-null, aligned `ptr` has `len` initialized values that nothing else touches while the reference lives.
#[cfg(all(feature = "c-api", not(target_arch = "wasm32")))]
pub(super) unsafe fn slice_mut<'a, T>(ptr: *mut T, len: usize) -> Option<&'a mut [T]> {
  if len == 0 {
    return Some(&mut []);
  }
  // SAFETY: not null, aligned and no longer than an array can be (`fits`); writable by the caller's contract.
  fits(ptr, len).then(|| unsafe { core::slice::from_raw_parts_mut(ptr, len) })
}
