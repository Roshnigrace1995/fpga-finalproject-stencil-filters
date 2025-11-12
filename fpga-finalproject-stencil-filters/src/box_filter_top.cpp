#include "box_filter.h"

static inline int clamp_i(int x, int lo, int hi) {
    return (x < lo) ? lo : (x > hi) ? hi : x;
}

void box_filter_top(const uint8_t in[IMG_SIZE],
                    uint8_t out[IMG_SIZE]) {
row_loop:
    for (int r = 0; r < IMG_ROWS; ++r) {
    col_loop:
        for (int c = 0; c < IMG_COLS; ++c) {

            int sum = 0;
        win_r:
            for (int dr = -HALF; dr <= HALF; ++dr) {
                int rr = clamp_i(r + dr, 0, IMG_ROWS - 1);
            win_c:
                for (int dc = -HALF; dc <= HALF; ++dc) {
                    int cc = clamp_i(c + dc, 0, IMG_COLS - 1);
                    sum += in[rr * IMG_COLS + cc];
                }
            }

            // 25 samples in 5x5 window
            uint8_t val = (uint8_t)(sum / (WN * WN));
            out[r * IMG_COLS + c] = val;
        }
    }
}
