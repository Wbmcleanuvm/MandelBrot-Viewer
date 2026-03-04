#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "combine.h"

struct Pixel { unsigned char r, g, b; };
// reads ppm
bool readPPM(const std::string& filename, int& w, int& h, std::vector<Pixel>& pixels) {
    std::ifstream f(filename, std::ios::binary);
    std::string magic;
    f >> magic >> w >> h;
    int maxCol;
    f >> maxCol;
    f.ignore(256, '\n'); // Skip newline
    pixels.resize(w * h);
    f.read(reinterpret_cast<char*>(pixels.data()), w * h * 3);
    return f.good();
}

void combinePPM(std::string ppm1, std::string ppm2){
    int w1, h1, w2, h2;
    std::vector<Pixel> img1, img2;
    readPPM(ppm1, w1, h1, img1);
    readPPM(ppm2, w2, h2, img2);

    std::ofstream out("mandelbrotOutput.ppm", std::ios::binary);
    out << "P6\n" << (w1 + w2) << " " << h1 << "\n255\n";

    // Write row by row
    for (int y = 0; y < h1; ++y) {
        // Write row from img1
        out.write(reinterpret_cast<char*>(&img1[y * w1]), w1 * sizeof(Pixel));
        // Write row from img2
        out.write(reinterpret_cast<char*>(&img2[y * w2]), w2 * sizeof(Pixel));
    }
}
