// tb_box_baseline.cpp  — baseline testbench with absolute path fallback
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <direct.h>   // _getcwd (Windows)
#include "../src/box_filter.h"
#include "pgm_io.h"

void box_filter_top(const uint8_t in[IMG_SIZE], uint8_t out[IMG_SIZE]);

// 1) Absolute path (edit this to match your machine exactly)
static const char* ABS_IMG  = "C:/Vivado_Projects/final_project_noisy/images/cameraman_noisy.pgm";
static const char* ABS_OUT  = "C:/Vivado_Projects/final_project_noisy/images/box_hls_out_baseline.pgm";

// 2) Relative fallbacks (works if you later run from project root)
static const char* REL_CANDS[] = {
    "../../../images/cameraman_noisy.pgm",
    "../../../../../images/cameraman_noisy.pgm",
    "../../../../images/cameraman_noisy.pgm",
    "../images/cameraman_noisy.pgm"
};
static const int N_REL = sizeof(REL_CANDS)/sizeof(REL_CANDS[0]);

static const char* pick_input(uint8_t* buf) {
    // Try absolute first
    if (read_pgm_u8(ABS_IMG, buf, IMG_ROWS, IMG_COLS)) return ABS_IMG;
    // Then try relatives
    for (int i = 0; i < N_REL; ++i) {
        if (read_pgm_u8(REL_CANDS[i], buf, IMG_ROWS, IMG_COLS)) return REL_CANDS[i];
    }
    return nullptr;
}

int main() {
    static uint8_t in [IMG_SIZE];
    static uint8_t out[IMG_SIZE];

    // Print current working dir to debug path issues
    char cwd[1024]; if (_getcwd(cwd, sizeof(cwd))) std::printf("CWD: %s\n", cwd);

    const char* used = pick_input(in);
    if (!used) {
        std::puts("ERROR: could not locate a valid PGM P5 512x512 image at any known path.");
        std::puts("Tried: ABS_IMG and several relative candidates.");
        return 1;
    }
    std::printf("Using input: %s\n", used);

    box_filter_top(in, out);

    // Always write to absolute path so you know where the file lands
    if (!write_pgm_u8(ABS_OUT, out, IMG_ROWS, IMG_COLS)) {
        std::printf("ERROR: failed to write %s\n", ABS_OUT);
        return 1;
    }
    std::printf("Wrote %s\n", ABS_OUT);
    return 0;
}
