import pygame
import os
import platform
import subprocess
from subprocess import Popen, PIPE, check_output

def runCpp(moveX, moveY, zoom):
    # Create a.exe (Windows implementation)
    #subprocess.check_output("g++ -std=c++17 Fractal.cpp",stdin=None,stderr=subprocess.STDOUT,shell=True)
    Popen(f'a.exe {moveX} {moveY} {zoom}', shell=True)

    #if platform.system() == 'Windows':
        #sends mouseX and mouseY respectively


def runPyGame():
    pygame.init()
    subprocess.check_output("g++ -std=c++17 Fractal.cpp",stdin=None,stderr=subprocess.STDOUT,shell=True)
    screen = pygame.display.set_mode((500, 500))
    # Define the path to your PPM file

    moveY = 0.0
    moveX = 0.0
    zoom = 0.005
    newFrame = False
    running = True

    runCpp(moveX,moveY, zoom)
    ppm_file_path = os.path.join('mandelbrotOutput.ppm')
    # Load the PPM image into a Surface object
    try:
        #load image from ppm
        mandelbrot_image = pygame.image.load(ppm_file_path).convert()
        #converts to pygame.surface object

    except pygame.error as e:
        print(f"Error loading image: {e}")

    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False
            if event.type == pygame.KEYDOWN:
                if event.key == pygame.K_z:
                    zoom = zoom / 1.10
                    print(zoom)
                    newFrame = True
                if event.key == pygame.K_x:
                    zoom = zoom * 1.10
                    print(zoom)
                    newFrame = True
                if event.key == pygame.K_RIGHT:
                    print("Right arrow key pressed")
                    moveX += 0.05
                    print(moveX)
                    newFrame = True
                if event.key == pygame.K_LEFT:
                    print("Left arrow key pressed")
                    moveX += -0.05
                    newFrame = True
                if event.key == pygame.K_UP:
                    print("UP arrow key pressed")
                    moveY += 0.05
                    newFrame = True
                if event.key == pygame.K_DOWN:
                    print("DOWN arrow key pressed")
                    moveY += -0.05
                    newFrame = True
                if newFrame:
                    runCpp(moveX,moveY, zoom)
        #rerender mandelbrot if computation is done
        if newFrame:
            try:
                mandelbrot_image = pygame.image.load(ppm_file_path).convert()
                newFrame = False
            except FileNotFoundError:
                pass
                # print(f"New Image being processed")

        screen.blit(mandelbrot_image, (0, 0))

        pygame.display.flip()
    pygame.quit()
    os.remove("a.exe")




