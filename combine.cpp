#include <iostream>
#include <fstream>
#include <vector>
#include <string>

struct Pixel { unsigned char r, g, b; };
// reads ppm into a struct of pixels with their RGB Values 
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

void combinePPM(std::string ppm1, std::string ppm2,std::string ppm3, std::string ppm4){
    int w1, h1, w2, h2,w3, h3, w4, h4;
    std::vector<Pixel> img1, img2, img3, img4;
    readPPM(ppm1, w1, h1, img1);
    readPPM(ppm2, w2, h2, img2);
    readPPM(ppm3, w3, h3, img3);
    readPPM(ppm4, w4, h4, img4);

    std::ofstream out("mandelbrotOutput.ppm", std::ios::binary);
    out << "P6\n" << (1000) << " " << 1000 << "\n255\n";

    // Write row by row top half
    for (int y = 0; y < h1; ++y) {
        // Write row from img1
        out.write(reinterpret_cast<char*>(&img1[y * w1]), w1 * sizeof(Pixel));
        // Write row from img2
        out.write(reinterpret_cast<char*>(&img2[y * w2]), w2 * sizeof(Pixel));
    }
    //bottom half
    for (int y = 0; y < h3; ++y) {
        out.write(reinterpret_cast<char*>(&img3[y * w3]), w3 * sizeof(Pixel));
   
        out.write(reinterpret_cast<char*>(&img4[y * w4]), w4 * sizeof(Pixel));
    }
}
