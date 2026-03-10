#include <iostream>
#include <fstream>
#include <complex>

using namespace std;

// double Move(int m, double distance, double initialZoom, double zoom);

int main(int argc, char* argv[])
{
    double moveX = std::stod(argv[1]);
    double moveY = std::stod(argv[2]);
    double zoom = std::stod(argv[3]);
    double startX{-0.75};
    double startY{0.0};
    const int width{500};
    const int height{500};

    const int maxIterations{100};
    int iterations{0};
    FILE *f = fopen("mandelbrotOutput.ppm", "wb");
    
    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", width, height);
    fprintf(f, "255\n");

    for (int y = 0; y < height; y++) 
    {
        for (int x = 0; x < width; x++) 
        {
            iterations = 0;

            double cX = startX + moveX + (x - width / 2.0) * zoom; // Coordinate * Zoom
            double cY = startY + moveY - (y - height / 2.0) * zoom;
            
            double zX = 0.0;
            double zY = 0.0;

            // While the result of our complex equation z is less than 4, therefore still a stable number in the madelbrot set
            while ((zX * zX + zY * zY) <= 4 && iterations < maxIterations)
            {
                double temp = zX * zX - zY * zY + cX;
                zY = 2*zX*zY + cY;
                zX = temp;

                iterations += 1;
            }
            
            // if iterations reach maxIterations then color pixel black, this is apart of the mandelbrot set
            unsigned char color;
            if (iterations == maxIterations) 
            {
                fputc(0, f);
                fputc(0, f);
                fputc(0, f);
            }
            else // compute gradient of color for how long it was stable in the bounds of the mandelbrot set
            {
                color = (unsigned char)(255 * (iterations) / maxIterations);
                fputc((color), f);      // Red
                fputc((color), f);      // Green  
                fputc((color), f);      // Blue
            }
        }
    }

    fclose(f);
        
    return 0;
}

// Original mandelBrot (Old code too slow)
// std::complex<double> mandelBrot(std::complex<double> z, std::complex<double> c)
// {
//     return z * z + c;
// }

// // Another cool fractal
// std::complex<double> mandelBrot2(std::complex<double> z, std::complex<double> c, FILE *f)
// {
//     return std::pow(z, 5) + c;
// }

// // This one doesn't work
// std::complex<double> mandelBrot3(std::complex<double> z, std::complex<double> c, FILE *f)
// {
//     return z - (std::pow((z - 1.0), 3)/(3.0 * std::pow(z, 2))) + c;
// }