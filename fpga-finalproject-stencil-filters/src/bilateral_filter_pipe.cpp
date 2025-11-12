#include "bilateral_filter_pipe.h"
#include <math.h>

static inline int clampi(int x, int lo, int hi) {
    return (x < lo) ? lo : (x > hi) ? hi : x;
}

// integer 5×5 spatial kernel (σ≈1), sum=273
static const int G5I[5][5] = {
    { 1,  4,  7,  4, 1},
    { 4, 16, 26, 16, 4},
    { 7, 26, 41, 26, 7},
    { 4, 16, 26, 16, 4},
    { 1,  4,  7,  4, 1}
};

static void build_range_lut(float lut[256], float sigma_r) {
    const float two_sig2 = 2.0f * sigma_r * sigma_r;
    for (int d = 0; d < 256; ++d) lut[d] = expf(-(float)(d*d) / two_sig2);
}

void bilateral_pipelined(const pix_t in[IMG_SIZE], pix_t out[IMG_SIZE],
                         float sigma_r)
{
#pragma HLS INLINE off

    // ---- Precompute spatial weights in float and fully partition ----
    float G5f[5][5];
#pragma HLS ARRAY_PARTITION variable=G5f complete dim=0
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            G5f[r][c] = (float)G5I[r][c] / 273.0f;

    // ---- Range LUT (partitioned for parallel lookups) ----
    float rangeLUT[256];
#pragma HLS ARRAY_PARTITION variable=rangeLUT cyclic factor=16 dim=1
    build_range_lut(rangeLUT, sigma_r);

    // ---- 5 line-buffers to build a sliding 5×5 window ----
    pix_t linebuf[5][IMG_COLS];
#pragma HLS DEPENDENCE variable=linebuf inter false
#pragma HLS RESOURCE   variable=linebuf core=RAM_2P_BRAM
#pragma HLS ARRAY_PARTITION variable=linebuf complete dim=1

    // Initialize line-buffers with the first 5 rows (clamped at top edge)
    init_rows:
    for (int k = 0; k < 5; ++k) {
        int rr = clampi(k-2, 0, IMG_ROWS-1);
        init_cols:
        for (int c = 0; c < IMG_COLS; ++c) {
#pragma HLS PIPELINE II=1
            linebuf[k][c] = in[rr*IMG_COLS + c];
        }
    }

    // Sliding 5×5 window (fully partitioned so we can UNROLL the kernel)
    pix_t win[5][5];
#pragma HLS ARRAY_PARTITION variable=win complete dim=0

    row_loop:
    for (int r = 0; r < IMG_ROWS; ++r) {

        // For each row, prefill window columns for c=0 (cols -2..+2 with clamping)
        preload_col:
        for (int wc = 0; wc < 5; ++wc) {
#pragma HLS UNROLL
            int cc = clampi(wc-2, 0, IMG_COLS-1);
            for (int wr = 0; wr < 5; ++wr) {
#pragma HLS UNROLL
                win[wr][wc] = linebuf[wr][cc];
            }
        }

        col_loop:
        for (int c = 0; c < IMG_COLS; ++c) {
#pragma HLS PIPELINE II=1

            // Shift window left by 1 col
            shift_rows:
            for (int wr = 0; wr < 5; ++wr) {
#pragma HLS UNROLL
                win[wr][0] = win[wr][1];
                win[wr][1] = win[wr][2];
                win[wr][2] = win[wr][3];
                win[wr][3] = win[wr][4];
            }

            // Bring in the new rightmost column from line-buffers
            int c_new = clampi(c+2, 0, IMG_COLS-1);
            load_newcol:
            for (int wr = 0; wr < 5; ++wr) {
#pragma HLS UNROLL
                win[wr][4] = linebuf[wr][c_new];
            }

            // ---- Bilateral accumulation over the 5×5 window ----
            const int center = (int)win[2][2];
            float wsum = 0.0f;
            float xsum = 0.0f;

            kernel_r:
            for (int wr = 0; wr < 5; ++wr) {
#pragma HLS UNROLL
                kernel_c:
                for (int wc = 0; wc < 5; ++wc) {
#pragma HLS UNROLL
                    int nb = (int)win[wr][wc];
                    int d  = nb - center; if (d < 0) d = -d;
                    float w = G5f[wr][wc] * rangeLUT[d];
                    wsum += w;
                    xsum += w * (float)nb;
                }
            }

            float val = (wsum > 1e-12f) ? (xsum / wsum) : (float)center;
            int ival  = (int)floorf(val + 0.5f);
            if (ival < 0)   ival = 0;
            if (ival > 255) ival = 255;
            out[r*IMG_COLS + c] = (pix_t)ival;
        }

        // ---- Slide line-buffers down by one row and load the next source row ----
        // Move LB rows up: [0]<= [1] <= [2] <= [3] <= [4]
        lb_shift:
        for (int k = 0; k < 4; ++k) {
            for (int c = 0; c < IMG_COLS; ++c) {
#pragma HLS PIPELINE II=1
                linebuf[k][c] = linebuf[k+1][c];
            }
        }

        // Load the new bottom row (r+3, clamped at bottom edge)
        int rr_new = clampi(r+3, 0, IMG_ROWS-1);
        lb_load:
        for (int c = 0; c < IMG_COLS; ++c) {
#pragma HLS PIPELINE II=1
            linebuf[4][c] = in[rr_new*IMG_COLS + c];
        }
    }
}
