# MandelBrot Fractal Generator/Viewer by Zach Taylor and Will Mclean

REQUIREMENTS: PyGame

For this project we generated the mandelbrot set in C++ writing to a ppm file which is then
displayed in Python with the PyGame library. We worked to find more optimizations and multithreading
to make the fractal generation fast enough to explore. We then used a color pallet to style the 
MandelBrot set based on the number of iterations for each pixel.

The logic loop and prompting the C++ file is done in Python. All of the computation is done in 
C++.

Python was useful for getting user input and displaying our images. Python is also very easy to use
and we had very little problems implementing basic ideas in our main python file.
C++ was extremely useful for the sheer amount of computation that was needed for this project. Using multithreading made our program four times faster and using a simple math compiler flag probably increased the speed of computation by another ten times. This would not have been able to 
run without an efficient language like C++.

In the function runCpp, python calls our script fractal.cpp with command line arguments passed for user input.

Sometimes the movement keys get flipped after zooming in and zooming out, likely a problem with a negative somewhere.

With more time I would be interested in displaying more fractals, especially the Buddhabrot Fractal.

The color pallet I used is the same color pallet used on the wikipedia for MandelBrot Set.

GRADING:

40/40 - This program had a good amount of complexity and needed a good amount of trouble shooting to make work properly.
20/20 - I don't think there were any other languages we could add to make this program more efficient or impressive. Python and C++ worked together very well to give our finished product.
20/20 - C++ came in handy to do all of our hard computations and python worked effectively to display our graphics that C++ created.
20/20 - We constantly pass command line arguments from python to C++ tracking our user input that 
is then added to the coordinate system in C++.