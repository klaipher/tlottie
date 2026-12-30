//! Optional native and WebAssembly bindings.

#[cfg(any(all(feature = "c-api", not(target_arch = "wasm32")), all(feature = "wasm", target_arch = "wasm32")))]
mod slice;

#[cfg(all(feature = "c-api", not(target_arch = "wasm32")))]
pub(crate) mod c_api;

#[cfg(all(feature = "wasm", target_arch = "wasm32"))]
pub(crate) mod wasm;
