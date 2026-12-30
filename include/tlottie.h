#ifndef TLOTTIE_H
#define TLOTTIE_H

#include <stddef.h>
#include <stdint.h>

/* Annotations for importers and checkers (Swift's safe interop, clang's
   analyses): which pointers may be NULL, which length bounds each, and that no
   pointer is kept after the call. Empty for other compilers. */
#ifdef __clang__
#if __has_feature(nullability)
#define TLOTTIE_NULLABLE _Nullable
#endif
#if __has_attribute(noescape)
#define TLOTTIE_NOESCAPE __attribute__((__noescape__))
#endif
#if __has_feature(bounds_attributes) || __has_feature(bounds_safety_attributes)
#define TLOTTIE_COUNTED_BY_OR_NULL(n) __attribute__((__counted_by_or_null__(n)))
#define TLOTTIE_SIZED_BY_OR_NULL(n) __attribute__((__sized_by_or_null__(n)))
#endif
#endif
#ifndef TLOTTIE_NULLABLE
#define TLOTTIE_NULLABLE
#endif
#ifndef TLOTTIE_NOESCAPE
#define TLOTTIE_NOESCAPE
#endif
#ifndef TLOTTIE_COUNTED_BY_OR_NULL
#define TLOTTIE_COUNTED_BY_OR_NULL(n)
#define TLOTTIE_SIZED_BY_OR_NULL(n)
#endif

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wnullability-extension" /* for -pedantic builds */
#endif

/* One instance is for one thread at a time: rendering changes it. Different instances are independent. */
typedef struct TLottieInstance TLottieInstance;

enum TlottieFitzModifier {
  TLOTTIE_FITZ_NONE = 0,
  TLOTTIE_FITZ_TYPE_12 = 1,
  TLOTTIE_FITZ_TYPE_3 = 2,
  TLOTTIE_FITZ_TYPE_4 = 3,
  TLOTTIE_FITZ_TYPE_5 = 4,
  TLOTTIE_FITZ_TYPE_6 = 5,
};

typedef struct TLottieLayerColorReplacement {
  const uint8_t * TLOTTIE_COUNTED_BY_OR_NULL(layer_name_prefix_len) TLOTTIE_NULLABLE layer_name_prefix;
  size_t layer_name_prefix_len;
  /* Straight-alpha 0xAARRGGBB. */
  uint32_t color;
} TLottieLayerColorReplacement;

typedef struct TLottieColorReplacement {
  /* Android 0xAARRGGBB values are accepted. Alpha bytes are ignored and the
     animation's original alpha is preserved. */
  uint32_t source_color;
  uint32_t target_color;
} TLottieColorReplacement;

/*
 * Byte order of every pixel an instance renders. Selected once at parse
 * time by pre-swapping the model's colors, so it costs nothing per frame.
 */
enum TlottieChannelOrder {
  /* 0xAABBGGRR words: [R, G, B, A] bytes. Android ARGB_8888. */
  TLOTTIE_CHANNEL_RGBA = 0,
  /* 0xAARRGGBB words: [B, G, R, A] bytes. Qt ARGB32_Premultiplied,
     DXGI B8G8R8A8_UNORM, Cairo ARGB32. */
  TLOTTIE_CHANNEL_BGRA = 1,
};

enum TlottieStatus {
  TLOTTIE_OK = 0,
  TLOTTIE_ERROR_INVALID_ARGUMENT = -1,
  TLOTTIE_ERROR_BUFFER_TOO_SMALL = -2,
  TLOTTIE_ERROR_RENDER = -3,
};

/* Parses JSON and creates a CPU renderer. Returns NULL on failure. */
TLottieInstance * TLOTTIE_NULLABLE tlottie_new(
    const uint8_t * TLOTTIE_SIZED_BY_OR_NULL(json_len) TLOTTIE_NULLABLE TLOTTIE_NOESCAPE json_ptr,
    size_t json_len);

/*
 * Like tlottie_new, with parse-time customization. Layer prefixes do not
 * include the legacy trailing "**"; matching and color replacement happen
 * once while the instance is created.
 *
 * channel_order is one of TLOTTIE_CHANNEL_*. Color replacements are always
 * given as 0xAARRGGBB, whichever order is selected.
 */
TLottieInstance * TLOTTIE_NULLABLE tlottie_new_with_options(
    const uint8_t * TLOTTIE_SIZED_BY_OR_NULL(json_len) TLOTTIE_NULLABLE TLOTTIE_NOESCAPE json_ptr,
    size_t json_len,
    uint32_t fitz_modifier,
    const TLottieLayerColorReplacement * TLOTTIE_COUNTED_BY_OR_NULL(replacements_len) TLOTTIE_NULLABLE TLOTTIE_NOESCAPE replacements,
    size_t replacements_len,
    const TLottieColorReplacement * TLOTTIE_COUNTED_BY_OR_NULL(color_replacements_len) TLOTTIE_NULLABLE TLOTTIE_NOESCAPE color_replacements,
    size_t color_replacements_len,
    uint32_t channel_order);

/* NULL is accepted. Other pointers must have come from tlottie_new. */
void tlottie_drop(TLottieInstance * TLOTTIE_NULLABLE renderer);

uint32_t tlottie_width(const TLottieInstance * TLOTTIE_NULLABLE renderer);
uint32_t tlottie_height(const TLottieInstance * TLOTTIE_NULLABLE renderer);
float tlottie_frame_rate(const TLottieInstance * TLOTTIE_NULLABLE renderer);
uint32_t tlottie_frame_count(const TLottieInstance * TLOTTIE_NULLABLE renderer);

/*
 * Renders width * height premultiplied RGBA8 pixels into out. Each word is
 * 0xAABBGGRR, giving [R, G, B, A] bytes on little-endian targets. out_len is
 * measured in uint32_t pixels. Nonzero antialias enables AA. This default
 * entry point clears out before rendering.
 */
int32_t tlottie_render(
    TLottieInstance * TLOTTIE_NULLABLE renderer,
    float frame,
    uint32_t width,
    uint32_t height,
    uint32_t * TLOTTIE_COUNTED_BY_OR_NULL(out_len) TLOTTIE_NULLABLE TLOTTIE_NOESCAPE out,
    size_t out_len,
    uint32_t antialias);

/*
 * Like tlottie_render, with an explicit maximum curve-flattening error in
 * device pixels. curve_tolerance must be finite and greater than zero.
 * Smaller values improve geometric accuracy at a performance cost. Nonzero
 * clear resets the output first; zero composites over its existing
 * premultiplied pixels.
 */
int32_t tlottie_render_with_options(
    TLottieInstance * TLOTTIE_NULLABLE renderer,
    float frame,
    uint32_t width,
    uint32_t height,
    uint32_t * TLOTTIE_COUNTED_BY_OR_NULL(out_len) TLOTTIE_NULLABLE TLOTTIE_NOESCAPE out,
    size_t out_len,
    uint32_t antialias,
    float curve_tolerance,
    uint32_t clear);

/*
 * Renders width * height bytes directly into an Alpha8 bitmap. Unlike the
 * RGBA APIs above, out_len is measured in bytes and no color conversion is
 * performed.
 */
int32_t tlottie_render_alpha8(
    TLottieInstance * TLOTTIE_NULLABLE renderer,
    float frame,
    uint32_t width,
    uint32_t height,
    uint8_t * TLOTTIE_COUNTED_BY_OR_NULL(out_len) TLOTTIE_NULLABLE TLOTTIE_NOESCAPE out,
    size_t out_len,
    uint32_t antialias);

/* Nonzero clear resets out first; zero composites over existing alpha. */
int32_t tlottie_render_alpha8_with_options(
    TLottieInstance * TLOTTIE_NULLABLE renderer,
    float frame,
    uint32_t width,
    uint32_t height,
    uint8_t * TLOTTIE_COUNTED_BY_OR_NULL(out_len) TLOTTIE_NULLABLE TLOTTIE_NOESCAPE out,
    size_t out_len,
    uint32_t antialias,
    float curve_tolerance,
    uint32_t clear);

#ifdef __clang__
#pragma clang diagnostic pop
#endif
#ifdef __cplusplus
}
#endif

#endif /* TLOTTIE_H */
