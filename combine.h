#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#ifndef M3OEP_ZTAYLOR4_WBMCLEANUVM_COMBINE_H
#define M3OEP_ZTAYLOR4_WBMCLEANUVM_COMBINE_H

struct Pixel { unsigned char r, g, b; };

bool readPPM(const std::string& filename, int& w, int& h, std::vector<Pixel>& pixels);

void combinePPM(std::string ppm1, std::string ppm2);

#endif //M3OEP_ZTAYLOR4_WBMCLEANUVM_COMBINE_H