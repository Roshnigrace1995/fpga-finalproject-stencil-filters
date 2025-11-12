#ifndef BILATERAL_FILTER_BASE_H
#define BILATERAL_FILTER_BASE_H

#include <ap_int.h>
#include <ap_fixed.h>

// ---------- Image geometry (set to your size) ----------
#define IMG_ROWS 512
#define IMG_COLS 512
#define IMG_SIZE (IMG_ROWS * IMG_COLS)

// ---------- Typedefs ----------
typedef ap_uint<8>  pix_t;               // 8-bit grayscale pixel
typedef ap_fixed<16,2> wfix_t;           // weight fixed-point
typedef ap_fixed<32,8> accfix_t;         // accumulator fixed-point

// ---------- Public top ----------
void bilateral_baseline(const pix_t in[IMG_SIZE], pix_t out[IMG_SIZE],
                        float sigma_r = 20.0f);

#endif // BILATERAL_FILTER_BASE_H
