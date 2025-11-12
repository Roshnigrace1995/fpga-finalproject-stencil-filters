#include <iostream>
#include <vector>
#include <cstring>
#include "../src/bilateral_filter_base.h"
#include "pgm_io.h"

// Helper functions to convert between std::vector and HLS arrays
static void vec_to_arr(const std::vector<unsigned char>& v, pix_t a[]) {
    for (size_t i = 0; i < v.size(); ++i)
        a[i] = (pix_t)v[i];
}

static void arr_to_vec(const pix_t a[], std::vector<unsigned char>& v) {
    for (size_t i = 0; i < v.size(); ++i)
        v[i] = (unsigned char)a[i];
}

int main() {
    try {
        // ✅ Absolute paths (update if needed)
        const std::string in_path  = "C:/Vivado_Projects/final_project_bilateral5x5/images/cameraman_noisy.pgm";
        const std::string out_path = "C:/Vivado_Projects/final_project_bilateral5x5/images/bilateral_baseline_out.pgm";

        int rows = 0, cols = 0;
        std::vector<unsigned char> in_u8;

        // Read input image
        read_pgm_u8(in_path, rows, cols, in_u8);

        // Validate image size
        if (rows != IMG_ROWS || cols != IMG_COLS) {
            std::cerr << "Input image size (" << rows << "x" << cols
                      << ") does not match compile-time constants ("
                      << IMG_ROWS << "x" << IMG_COLS << ").\n";
            return 1;
        }

        static pix_t in_img[IMG_SIZE];
        static pix_t out_img[IMG_SIZE];

        vec_to_arr(in_u8, in_img);

        // Run baseline bilateral filter
        bilateral_baseline(in_img, out_img, 20.0f);  // sigma_r = 20

        std::vector<unsigned char> out_u8(IMG_SIZE);
        arr_to_vec(out_img, out_u8);

        // Write output image
        write_pgm_u8(out_path, rows, cols, out_u8.data());

        std::cout << "✅ CSIM done successfully.\n";
        std::cout << "Output image saved to: " << out_path << "\n";
        return 0;
    }
    catch (const std::exception &e) {
        std::cerr << "❌ Error: " << e.what() << "\n";
        return 2;
    }
}
