// tb_gaussian.cpp (absolute paths + verified PGM I/O)
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Correct include path to header
#include "../src/gaussian_filter.h"

// ----------------------------------------------------------
// ----------- Simple binary PGM reader/writer --------------
// ----------------------------------------------------------
static bool read_pgm(const char* path, pix_t img[IMG_SIZE]) {
    FILE* f = fopen(path, "rb");
    if (!f) {
        printf("❌ Error: could not open %s\n", path);
        return false;
    }

    char magic[3] = {0};
    if (fscanf(f, "%2s", magic) != 1 || strcmp(magic, "P5") != 0) {
        printf("❌ Invalid PGM format (must be P5)\n");
        fclose(f);
        return false;
    }

    // Skip comments and whitespace
    int c = fgetc(f);
    while (c == '#') {
        while (c != '\n' && c != EOF) c = fgetc(f);
        c = fgetc(f);
    }
    ungetc(c, f);

    int w = 0, h = 0, maxv = 0;
    if (fscanf(f, "%d %d", &w, &h) != 2) {
        printf("❌ Failed to read width/height\n");
        fclose(f);
        return false;
    }
    if (fscanf(f, "%d", &maxv) != 1 || maxv != 255) {
        printf("❌ Invalid max value (must be 255)\n");
        fclose(f);
        return false;
    }
    fgetc(f); // consume single whitespace

    if (w != IMG_COLS || h != IMG_ROWS) {
        printf("❌ Image size mismatch: got %dx%d, expected %dx%d\n", w, h, IMG_COLS, IMG_ROWS);
        fclose(f);
        return false;
    }

    size_t n = fread(img, 1, IMG_SIZE, f);
    fclose(f);
    return n == IMG_SIZE;
}

static bool write_pgm(const char* path, const pix_t img[IMG_SIZE]) {
    FILE* f = fopen(path, "wb");
    if (!f) {
        printf("❌ Error: could not write to %s\n", path);
        return false;
    }
    fprintf(f, "P5\n%d %d\n255\n", IMG_COLS, IMG_ROWS);
    size_t n = fwrite(img, 1, IMG_SIZE, f);
    fclose(f);
    return n == IMG_SIZE;
}

// ----------------------------------------------------------
// --------------------- MAIN TEST --------------------------
// ----------------------------------------------------------

int main(int argc, char** argv) {

    // ✅ Use absolute paths so CSIM always finds your images
    const char* in_path  = "C:/Vivado_Projects/final_project_gaussian5x5/images/cameraman_noisy.pgm";
    const char* out_dir  = "C:/Vivado_Projects/final_project_gaussian5x5/images/";

    static pix_t in_img[IMG_SIZE];
    static pix_t out_base[IMG_SIZE];
    static pix_t out_pipe[IMG_SIZE];

    // --- Read input ---
    if (!read_pgm(in_path, in_img)) {
        printf("❌ Failed to read input image: %s\n", in_path);
        return 1;
    }
    printf("✅ Successfully read input image: %s\n", in_path);

    // --- Baseline Gaussian 5x5 ---
    gaussian5x5_baseline(in_img, out_base);
    char out1[512];
    snprintf(out1, sizeof(out1), "%sgaussian5x5_baseline_out.pgm", out_dir);
    if (write_pgm(out1, out_base))
        printf("✅ Baseline output written: %s\n", out1);
    else
        printf("❌ Failed to write baseline output\n");

    // --- Pipelined Gaussian 5x5 ---
    gaussian5x5_pipelined(in_img, out_pipe);
    char out2[512];
    snprintf(out2, sizeof(out2), "%sgaussian5x5_pipelined_out.pgm", out_dir);
    if (write_pgm(out2, out_pipe))
        printf("✅ Pipelined output written: %s\n", out2);
    else
        printf("❌ Failed to write pipelined output\n");

    printf("\n🎯 Simulation complete.\n");
    return 0;
}
