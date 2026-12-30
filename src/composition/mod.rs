//! Parsed Lottie composition model and JSON evaluation support.

#![forbid(unsafe_code)]
// Everything here reads a stranger's file: integers are checked or saturate, whatever the build flags (the renderer
// next door keeps plain arithmetic, so its hot loops pay nothing).
#![cfg_attr(not(test), deny(clippy::arithmetic_side_effects))]

pub(crate) mod json;
pub(crate) mod limits;
pub(crate) mod model;
pub(crate) mod options;
pub(crate) mod parse;
pub(crate) mod property;
pub(crate) mod swizzle;
