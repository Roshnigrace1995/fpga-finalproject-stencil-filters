#include "gaussian_filter.h"

static inline int clampi(int x, int lo, int hi) {
    return (x < lo) ? lo : (x > hi) ? hi : x;
}

void gaussian5x5_pipelined(const pix_t in_img[IMG_SIZE], pix_t out_img[IMG_SIZE]) {
#pragma HLS INLINE off

row_loop:
    for (int r = 0; r < IMG_ROWS; ++r) {
    col_loop:
        for (int c = 0; c < IMG_COLS; ++c) {
#pragma HLS PIPELINE II=1
            // Precompute clamped indices
            int r0 = clampi(r-2, 0, IMG_ROWS-1);
            int r1 = clampi(r-1, 0, IMG_ROWS-1);
            int r2 = r;
            int r3 = clampi(r+1, 0, IMG_ROWS-1);
            int r4 = clampi(r+2, 0, IMG_ROWS-1);

            int c0 = clampi(c-2, 0, IMG_COLS-1);
            int c1 = clampi(c-1, 0, IMG_COLS-1);
            int c2 = c;
            int c3 = clampi(c+1, 0, IMG_COLS-1);
            int c4 = clampi(c+2, 0, IMG_COLS-1);

            // Neighborhood loads (25)
            pix_t p00 = in_img[r0*IMG_COLS + c0]; pix_t p01 = in_img[r0*IMG_COLS + c1];
            pix_t p02 = in_img[r0*IMG_COLS + c2]; pix_t p03 = in_img[r0*IMG_COLS + c3];
            pix_t p04 = in_img[r0*IMG_COLS + c4];

            pix_t p10 = in_img[r1*IMG_COLS + c0]; pix_t p11 = in_img[r1*IMG_COLS + c1];
            pix_t p12 = in_img[r1*IMG_COLS + c2]; pix_t p13 = in_img[r1*IMG_COLS + c3];
            pix_t p14 = in_img[r1*IMG_COLS + c4];

            pix_t p20 = in_img[r2*IMG_COLS + c0]; pix_t p21 = in_img[r2*IMG_COLS + c1];
            pix_t p22 = in_img[r2*IMG_COLS + c2]; pix_t p23 = in_img[r2*IMG_COLS + c3];
            pix_t p24 = in_img[r2*IMG_COLS + c4];

            pix_t p30 = in_img[r3*IMG_COLS + c0]; pix_t p31 = in_img[r3*IMG_COLS + c1];
            pix_t p32 = in_img[r3*IMG_COLS + c2]; pix_t p33 = in_img[r3*IMG_COLS + c3];
            pix_t p34 = in_img[r3*IMG_COLS + c4];

            pix_t p40 = in_img[r4*IMG_COLS + c0]; pix_t p41 = in_img[r4*IMG_COLS + c1];
            pix_t p42 = in_img[r4*IMG_COLS + c2]; pix_t p43 = in_img[r4*IMG_COLS + c3];
            pix_t p44 = in_img[r4*IMG_COLS + c4];

            acc_t acc = 0;
            // Row 0: 1 4 6 4 1
            acc += (acc_t)p00 * 1;  acc += (acc_t)p01 * 4;  acc += (acc_t)p02 * 6;  acc += (acc_t)p03 * 4;  acc += (acc_t)p04 * 1;
            // Row 1: 4 16 24 16 4
            acc += (acc_t)p10 * 4;  acc += (acc_t)p11 * 16; acc += (acc_t)p12 * 24; acc += (acc_t)p13 * 16; acc += (acc_t)p14 * 4;
            // Row 2: 6 24 36 24 6
            acc += (acc_t)p20 * 6;  acc += (acc_t)p21 * 24; acc += (acc_t)p22 * 36; acc += (acc_t)p23 * 24; acc += (acc_t)p24 * 6;
            // Row 3: 4 16 24 16 4
            acc += (acc_t)p30 * 4;  acc += (acc_t)p31 * 16; acc += (acc_t)p32 * 24; acc += (acc_t)p33 * 16; acc += (acc_t)p34 * 4;
            // Row 4: 1 4 6 4 1
            acc += (acc_t)p40 * 1;  acc += (acc_t)p41 * 4;  acc += (acc_t)p42 * 6;  acc += (acc_t)p43 * 4;  acc += (acc_t)p44 * 1;

            out_img[r * IMG_COLS + c] = (pix_t)(acc >> 8); // divide by 256
        }
    }
}
