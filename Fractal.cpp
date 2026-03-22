#include <iostream>
#include <fstream>
#include <complex>
#include <thread>
#include <string>
#include <cstdio>
#include "combine.cpp"

using namespace std;

// Original mandelBrot
std::complex<double> mandelBrot(std::complex<double> z, std::complex<double> c);
void setColor(int r, int g, int b, FILE *f);

void drawMandelBrot(double panX,double panY, double zoom, int wanted_width, int wanted_height,int startX, int startY, int opFile);

int main(int argc, char* argv[])
//int main()
{
    double panX = std::stod(argv[1]);
    double panY = std::stod(argv[2]);
    double zoom = std::stod(argv[3]);


    //1 = TOPLEFT; 2 = TOPRIGHT; 3 = BOTLEFT; 4 = BOTRIGHT
    thread tOne(drawMandelBrot, panX, panY,zoom,500,500,0,0,1);
    thread tTwo(drawMandelBrot,panX,panY,zoom,500,500,500,0,2);
    thread tThree(drawMandelBrot,panX,panY,zoom,500,500,0,500,3);
    thread tFour(drawMandelBrot,panX,panY,zoom,500,500,500,500,4);
    tOne.join();
    tTwo.join();
    tThree.join();
    tFour.join();

    combinePPM("Thread1.ppm", "Thread2.ppm","Thread3.ppm", "Thread4.ppm");

    return 0;
}

void drawMandelBrot(double panX,double panY, double zoom, int wanted_width, int wanted_height, int startX, int startY, int opFile) {
    const int maxIterations{100};
    int width = {1000};
    int height = {1000};
    int iterations = {0};

    string fStr  = "Thread" + to_string(opFile) + ".ppm";
    const char* file = fStr.c_str();
  
    FILE *f = fopen(file, "wb");
    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", wanted_width, wanted_height);
    fprintf(f, "255\n");
    int x_offset = startX + wanted_width;
    int y_offset = startY + wanted_height;
    for (int y = startY ; y < y_offset; y++)
    {
        for (int x = startX; x < x_offset; x++)
        {
            iterations = 0;

            double originX = -.075;
            double originY = 0.0;
            double cX = originX + panX + (x - width / 2.0) * zoom; // Coordinate * Zoom
            double cY = originY + panY - (y - height / 2.0) * zoom;

            double zX = 0.0;
            double zY = 0.0;

            // While the result of our complex equation z is less than 4, therefore still a stable number in the madelbrot set
            while ((zX * zX + zY * zY) <= 4 && iterations < maxIterations)
            {
                double temp = zX * zX - zY * zY + cX;
                zY = 2*zX*zY + cY;
                zX = temp;

                // Burning Ship Fractal
                // double temp = zX * zX - zY * zY + cX;
                // zY = abs(2*zX*zY) + cY;
                // zX = temp;

                iterations += 1;
            }
            
            if (iterations < maxIterations && iterations > 0) {
                const int palette[16][3] = {
                    {66, 30, 15},  
                    {25, 7, 26},   
                    {9, 1, 47},    
                    {4, 4, 73},
                    {0, 7, 100},   
                    {12, 44, 138}, 
                    {24, 82, 177},  
                    {57, 125, 209},
                    {134, 181, 229},
                    {211, 236, 248},
                    {241, 233, 191},
                    {248, 201, 95},
                    {255, 170, 0}, 
                    {204, 128, 0}, 
                    {153, 87, 0},   
                    {106, 52, 3}
                };
                int i = iterations % 16;
                setColor(palette[i][0], palette[i][1], palette[i][2], f);
            }
            else setColor(0, 0, 0, f);
        }
    }
    fclose(f);
    cout << "finished writing" + to_string(opFile) << endl;
}

void setColor (int r, int g, int b, FILE *f) 
{
    fputc(r, f);
    fputc(g, f);
    fputc(b, f);
}

// These are innefficent and no longer needed

// complex<double> mandelBrot(std::complex<double> z, std::complex<double> c)
// {
//     return z * z + c;
// }

// // Another cool fractal
// complex<double> mandelBrot2(std::complex<double> z, std::complex<double> c, FILE *f)
// {
//     return std::pow(z, 5) + c;
// }

// // This one doesn't work
// std::complex<double> mandelBrot3(std::complex<double> z, std::complex<double> c, FILE *f)
// {
//     return z - (std::pow((z - 1.0), 3)/(3.0 * std::pow(z, 2))) + c;
// }