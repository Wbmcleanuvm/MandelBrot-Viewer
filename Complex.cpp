#include <iostream> 
#include <complex>

// n is the index, c is number to be tested
std::complex<int> complex(int n, std::complex<int> c) 
{
    if (n == 0) 
    {
        return std::complex<int>(0, 0);
    }
    else 
    {
        // Get the previous value: z_{n-1}
        std::complex<int> prev = complex(n - 1, c);
        
        // Return z_{n-1}^2 + c
        return (prev * prev) + c;
    }
}

int main() 
{
    for (int i = 0; i < 10; i++) 
    {
        std::complex<int> c(1, 0);
        std::cout << "Result: " << complex(i, c) << std::endl;
    }

    return 0;
}