#include <iostream>
#include <fstream>
#include <complex>

using namespace std;

// Original mandelBrot
std::complex<double> mandelBrot(std::complex<double> z, std::complex<double> c, FILE *f) 
{
    return z * z + c;
}

// Another cool fractal
std::complex<double> mandelBrot2(std::complex<double> z, std::complex<double> c, FILE *f) 
{
    return std::pow(z, 5) + c;
}

// This one doesn't work
std::complex<double> mandelBrot3(std::complex<double> z, std::complex<double> c, FILE *f) 
{
    return z - (std::pow((z - 1.0), 3)/(3.0 * std::pow(z, 2))) + c;
}

int main(int argc, char* argv[])
{
    double mouseX = std::stod(argv[1]);
    double mouseY = std::stod(argv[2]);
    const int width{1000};
    const int height{1000};
    double xCord{(mouseX / 1000) * 2} ; // 0.0 - 2.0 / 1.0 is Origin
    //double yCord{(mouseY / 1000) * 2}; // 0.0 - 2.0 / 1.0 is Origin
    double yCord{1.0};
    double zoom{4.0};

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

            // Set screen to center of complex plane
            double realX = (x - width / (1.0 + xCord)) * zoom / width; // Coordinate * Zoom
            double realY = (y - height / (1.0 +  yCord)) * zoom / height;

            // double testX = (realX / 4);
            // double testY = (realY / 4);

            // realX = testX;
            // realY = testY;
            
            // Let C = the coordinate for each pixel in the complex plane
            std::complex<double> c(realX, realY);
            // Let Z = a empty complex number that you will use recursively
            std::complex<double> z(0.0, 0.0);

            // While the result of our complex equation z is less than 2, therefore still a stable number in the madelbrot set
            while (abs(z) <= 2 && iterations < maxIterations) 
            {
                z = mandelBrot(z, c, f);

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
                color = (unsigned char)(255 * iterations / maxIterations);
                fputc((color), f);      // Red
                fputc((color), f);      // Green  
                fputc((color + 100), f);      // Blue
            }
        }
    }

    fclose(f);
        
    return 0;
}