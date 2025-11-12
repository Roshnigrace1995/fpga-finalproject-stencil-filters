#include "gaussian_filter.h"

static inline int clampi(int x, int lo, int hi) {
    return (x < lo) ? lo : (x > hi) ? hi : x;
}

// 5x5 Gaussian kernel (Pascal outer-product), sum = 256
static const ap_uint<6> K[5][5] = {
    { 1,  4,  6,  4, 1},
    { 4, 16, 24, 16, 4},
    { 6, 24, 36, 24, 6},
    { 4, 16, 24, 16, 4},
    { 1,  4,  6,  4, 1}
};

void gaussian5x5_baseline(const pix_t in_img[IMG_SIZE], pix_t out_img[IMG_SIZE]) {
#pragma HLS INLINE off

row_loop:
    for (int r = 0; r < IMG_ROWS; ++r) {
    col_loop:
        for (int c = 0; c < IMG_COLS; ++c) {
            acc_t acc = 0;

        kr_loop:
            for (int kr = -2; kr <= 2; ++kr) {
            kc_loop:
                for (int kc = -2; kc <= 2; ++kc) {
#pragma HLS LOOP_FLATTEN off
                    int rr = clampi(r + kr, 0, IMG_ROWS - 1);
                    int cc = clampi(c + kc, 0, IMG_COLS - 1);
                    pix_t p = in_img[rr * IMG_COLS + cc];
                    acc += (acc_t)p * (acc_t)K[kr + 2][kc + 2];
                }
            }

            out_img[r * IMG_COLS + c] = (pix_t)(acc >> 8); // divide by 256
        }
    }
}
