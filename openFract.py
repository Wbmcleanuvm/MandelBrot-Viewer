import pygame
import os
import platform
import subprocess
from subprocess import Popen, PIPE, check_output

def runCpp(mouseLoc):
    # Create a.exe (Windows implementation)
    #subprocess.check_output("g++ -std=c++17 Fractal.cpp",stdin=None,stderr=subprocess.STDOUT,shell=True)

    if platform.system() == 'Windows':
        #sends mouseX and mouseY respectively
        Popen(f'a.exe {mouseLoc[0]} {mouseLoc[1]}', shell=True, )

def runPyGame():
    pygame.init()
    screen = pygame.display.set_mode((1000, 1000))
    # Define the path to your PPM file
    ppm_file_path = os.path.join('mandelbrotOutput.ppm')
    # Load the PPM image into a Surface object
    try:
        #load image from ppm
        mandelbrot_image = pygame.image.load(ppm_file_path)
        #converts to pygame.surface object
        mandelbrot_image = mandelbrot_image.convert()

    except pygame.error as e:
        print(f"Error loading image: {e}")

    # ... you can now use image_surface in your game loop
    running = True
    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False
            if event.type == pygame.MOUSEBUTTONDOWN:
                mouseLoc = event.pos
                print(f"x:{mouseLoc[0]}? y:{mouseLoc[1]}?")
                #send x and y cord to cpp
                runCpp(mouseLoc)
                #rerender mandelbrot if computation is done
                try:
                    mandelbrot_image = pygame.image.load(ppm_file_path)
                    mandelbrot_image = mandelbrot_image.convert()
                except FileNotFoundError:
                    print(f"New Image being processed")

        screen.blit(mandelbrot_image, (0, 0))

        pygame.display.flip()
    pygame.quit()



