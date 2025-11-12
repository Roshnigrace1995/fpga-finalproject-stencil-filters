#include "bilateral_filter_base.h"
#include <math.h>

// ---- 5x5 spatial Gaussian (σ≈1), integer form; sum = 273 ----
static const int G5I[5][5] = {
    { 1,  4,  7,  4, 1},
    { 4, 16, 26, 16, 4},
    { 7, 26, 41, 26, 7},
    { 4, 16, 26, 16, 4},
    { 1,  4,  7,  4, 1}
};

static inline int clampi(int x, int lo, int hi) {
    return (x < lo) ? lo : (x > hi) ? hi : x;
}

// Build a 256-entry range LUT using float math to avoid underflow
static void build_range_lut_float(float lut[256], float sigma_r) {
    const float two_sig2 = 2.0f * sigma_r * sigma_r;
    for (int d = 0; d < 256; ++d) {
        lut[d] = expf(-(float)(d*d) / two_sig2);
    }
}

void bilateral_baseline(const pix_t in[IMG_SIZE], pix_t out[IMG_SIZE],
                        float sigma_r)
{
    // Normalize spatial kernel to unit sum in float for numerical stability
    float G5f[5][5];
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            G5f[r][c] = (float)G5I[r][c] / 273.0f;
        }
    }

    // Range LUT in float
    float rangeLUT[256];
    build_range_lut_float(rangeLUT, sigma_r);

    // Core bilateral filter (float accumulators for correctness)
    for (int r = 0; r < IMG_ROWS; ++r) {
        for (int c = 0; c < IMG_COLS; ++c) {
            const int idx = r * IMG_COLS + c;
            const int center = (int)in[idx];

            float wsum = 0.0f;
            float xsum = 0.0f;

            // 5x5 window
            for (int wr = -2; wr <= 2; ++wr) {
                for (int wc = -2; wc <= 2; ++wc) {
                    int rr = clampi(r + wr, 0, IMG_ROWS - 1);
                    int cc = clampi(c + wc, 0, IMG_COLS - 1);
                    int nidx = rr * IMG_COLS + cc;
                    int nb   = (int)in[nidx];

                    int d = nb - center;
                    if (d < 0) d = -d;

                    // Combined weight (spatial * range), all in float
                    float w = G5f[wr + 2][wc + 2] * rangeLUT[d];

                    wsum += w;
                    xsum += w * (float)nb;
                }
            }

            // Safe normalize (wsum should be ~1, but guard anyway)
            float val = (wsum > 1e-12f) ? (xsum / wsum) : (float)center;

            // Round & clamp to 8-bit
            int ival = (int)floorf(val + 0.5f);
            if (ival < 0)   ival = 0;
            if (ival > 255) ival = 255;

            out[idx] = (pix_t)ival;
        }
    }
}
