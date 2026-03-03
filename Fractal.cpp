#include <iostream>
#include <fstream>
#include <complex>
#include <thread>
#include <string>

using namespace std;

// Original mandelBrot
std::complex<double> mandelBrot(std::complex<double> z, std::complex<double> c);

void drawMandelBrot(int width ,int height,double moveX,double moveY, double zoom, int wanted_width, int wanted_height,int x, int y, int opFile);



int main(int argc, char* argv[])
{
    double moveX = std::stod(argv[1]);
    double moveY = std::stod(argv[2]);
    double zoom = std::stod(argv[3]);
    const int width{1000};
    const int height{1000};
    //double zoom{};

    const int maxIterations{100};
    int iterations{0};
    cout << "Outside the thread!";
    //thread 1
    thread tOne(drawMandelBrot,width, height, moveX, moveY,zoom,500,1000,0,0,1);
    tOne.join();



    /*FILE *f = fopen("mandelbrotOutput.ppm", "wb");
    
    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", width, height);
    fprintf(f, "255\n");

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++) 
        {
            iterations = 0;

            double realX = (x - width / 2.0 + moveX) * zoom / width; // Coordinate * Zoom
            double realY = (y - height / 2.0 + moveY) * zoom / height;

            // Let C = the coordinate for each pixel in the complex plane
            std::complex<double> c(realX, realY);
            // Let Z = a empty complex number that you will use recursively
            std::complex<double> z(0.0, 0.0);

            // While the result of our complex equation z is less than 2, therefore still a stable number in the madelbrot set
            while (abs(z) <= 2 && iterations < maxIterations)
            {
                z = mandelBrot(z, c);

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

    fclose(f);*/
        
    return 0;
}

void drawMandelBrot(int width ,int height,double moveX,double moveY, double zoom, int wanted_width, int wanted_height, int x, int y, int opFile) {
    const int maxIterations{100};
    std::cout << "Inside the thread!";
    int iterations{0};
    const char* file;
    if (opFile == 1) {
        file = "Thread1.ppm";
    }else {
        file = "Thread2.ppm";
    }
    FILE *f = fopen(file, "wb");
    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", width, height);
    fprintf(f, "255\n");
    for (y; y < wanted_height; y++)
    {
        for (x; x < wanted_width; x++)
        {
            iterations = 0;

            double realX = (x - width / 2.0 + moveX) * zoom / width; // Coordinate * Zoom
            double realY = (y - height / 2.0 + moveY) * zoom / height;

            // Let C = the coordinate for each pixel in the complex plane
            std::complex<double> c(realX, realY);
            // Let Z = a empty complex number that you will use recursively
            std::complex<double> z(0.0, 0.0);

            // While the result of our complex equation z is less than 2, therefore still a stable number in the madelbrot set
            while (abs(z) <= 2 && iterations < maxIterations)
            {
                z = mandelBrot(z, c);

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



}

std::complex<double> mandelBrot(std::complex<double> z, std::complex<double> c)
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