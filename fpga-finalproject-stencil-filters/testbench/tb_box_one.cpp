// tb_box_one.cpp — single testbench (one main) for Box filter
#include <cstdio>
#include <cstdint>
#include "../src/box_filter.h"
#include "pgm_io.h"

// Prototypes (provide sources accordingly)
void box_filter_top (const uint8_t in[IMG_SIZE], uint8_t out[IMG_SIZE]);
void box_filter_pipe(const uint8_t in[IMG_SIZE], uint8_t out[IMG_SIZE]);

// Absolute paths — edit if your folder differs
static const char* IN_PATH   = "C:/Vivado_Projects/final_project_noisy/images/cameraman_noisy.pgm";
static const char* OUT_BASE  = "C:/Vivado_Projects/final_project_noisy/images/box_hls_out_baseline.pgm";
static const char* OUT_PIPE  = "C:/Vivado_Projects/final_project_noisy/images/box_hls_out_pipe.pgm";

int main() {
    static uint8_t in [IMG_SIZE];
    static uint8_t out[IMG_SIZE];

    if (!read_pgm_u8(IN_PATH, in, IMG_ROWS, IMG_COLS)) {
        std::printf("ERROR: read %s failed (PGM P5 512x512)\n", IN_PATH);
        return 1;
    }
    std::printf("Using input: %s\n", IN_PATH);

#ifdef RUN_BASELINE
    box_filter_top(in, out);
    if (!write_pgm_u8(OUT_BASE, out, IMG_ROWS, IMG_COLS)) {
        std::puts("ERROR: write baseline failed");
        return 1;
    }
    std::printf("Wrote %s\n", OUT_BASE);
#endif

#ifdef RUN_PIPELINED
    box_filter_pipe(in, out);
    if (!write_pgm_u8(OUT_PIPE, out, IMG_ROWS, IMG_COLS)) {
        std::puts("ERROR: write pipelined failed");
        return 1;
    }
    std::printf("Wrote %s\n", OUT_PIPE);
#endif

#if !defined(RUN_BASELINE) && !defined(RUN_PIPELINED)
#  error "Define RUN_BASELINE or RUN_PIPELINED in C Simulation compiler options."
#endif

    return 0;
}
