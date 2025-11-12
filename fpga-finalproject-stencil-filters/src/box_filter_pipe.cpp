#include "box_filter.h"
#include <stdint.h>

// 5x5 Box filter with line buffers and sliding window, targeting II=1
void box_filter_pipe(const uint8_t in[IMG_SIZE],
                     uint8_t out[IMG_SIZE]) {
#pragma HLS INLINE off

    const int W = IMG_COLS;
    const int H = IMG_ROWS;

    // 5 line buffers (rows)
    uint8_t linebuf[WN][IMG_COLS];
#pragma HLS ARRAY_PARTITION variable=linebuf complete dim=1

    // 5x5 sliding window
    uint8_t win[WN][WN];
#pragma HLS ARRAY_PARTITION variable=win complete dim=0

    // Preload first 5 rows (bottom clamp)
preload_rows:
    for (int k = 0; k < WN; ++k) {
    preload_cols:
        for (int c = 0; c < W; ++c) {
#pragma HLS PIPELINE II=1
            int rr = (k < H) ? k : (H - 1);
            linebuf[k][c] = in[rr * W + c];
        }
    }

row_loop:
    for (int r = 0; r < H; ++r) {

        // which absolute/physical row to bring next
        int in_abs  = r + HALF + 1;
        int in_phys = (r + HALF + 1) % WN;

        // fill incoming row (bottom clamp)
fill_row:
        for (int c = 0; c < W; ++c) {
#pragma HLS PIPELINE II=1
            int rr = (in_abs < H) ? in_abs : (H - 1);
            linebuf[in_phys][c] = in[rr * W + c];
        }

        // prime window at column 0 (left clamp)
prime_window:
        for (int wr = 0; wr < WN; ++wr) {
            int phys = (r + wr) % WN;
            for (int wc = 0; wc < WN; ++wc) {
#pragma HLS PIPELINE II=1
                int src_c = wc - HALF; if (src_c < 0) src_c = 0;
                win[wr][wc] = linebuf[phys][src_c];
            }
        }

col_loop:
        for (int c = 0; c < W; ++c) {
#pragma HLS PIPELINE II=1

            int sum = 0;
            sum += win[0][0]+win[0][1]+win[0][2]+win[0][3]+win[0][4];
            sum += win[1][0]+win[1][1]+win[1][2]+win[1][3]+win[1][4];
            sum += win[2][0]+win[2][1]+win[2][2]+win[2][3]+win[2][4];
            sum += win[3][0]+win[3][1]+win[3][2]+win[3][3]+win[3][4];
            sum += win[4][0]+win[4][1]+win[4][2]+win[4][3]+win[4][4];

            out[r * W + c] = (uint8_t)(sum / (WN * WN));

            if (c < W - 1) {
                // shift 4 columns left
                for (int wr = 0; wr < WN; ++wr) {
#pragma HLS UNROLL
                    win[wr][0] = win[wr][1];
                    win[wr][1] = win[wr][2];
                    win[wr][2] = win[wr][3];
                    win[wr][3] = win[wr][4];
                }
                // insert new rightmost column (right clamp)
                int src_c = c + HALF + 1; if (src_c >= W) src_c = W - 1;
                for (int wr = 0; wr < WN; ++wr) {
#pragma HLS UNROLL
                    int phys = (r + wr) % WN;
                    win[wr][4] = linebuf[phys][src_c];
                }
            }
        }
    }
}
