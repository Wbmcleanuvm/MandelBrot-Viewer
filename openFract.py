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
    subprocess.check_output(
    "g++ -std=c++17 -O3 -march=native -ffast-math Fractal.cpp -lpthread",
    stdin=None,
    stderr=subprocess.STDOUT,
    shell=True
    )
    screen = pygame.display.set_mode((1000, 1000))
    # Define the path to your PPM file

    moveX = 0.0
    moveY = 0.0
    moveDis = 150
    zoom = 0.005
    initialZoom = 0.006
    newFrame = False
    running = True

    runCpp(moveX, moveY, zoom)
    ppm_file_path = os.path.join('mandelbrotOutput.ppm')
    # Load the PPM image into a Surface object
    try:
        #load image from ppm
        mandelbrot_image = pygame.image.load(ppm_file_path).convert()
        screen.blit(mandelbrot_image, (0, 0))
        #converts to pygame.surface object

    except pygame.error as e: 
        print(f"Error loading image: {e}")

    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False
            if event.type == pygame.KEYDOWN:
                if event.key == pygame.K_z:
                    initialZoom = zoom
                    zoom = abs(zoom / 1.10)
                    print(zoom)
                    newFrame = True
                if event.key == pygame.K_x:
                    initialZoom = zoom
                    zoom = abs(zoom * 1.10)
                    print(zoom)
                    newFrame = True
                if event.key == pygame.K_RIGHT:
                    print("Right arrow key pressed")
                    moveX += moveDis * (initialZoom - zoom)
                    print(moveX)
                    newFrame = True
                if event.key == pygame.K_LEFT:
                    print("Left arrow key pressed")
                    moveX += -moveDis * (initialZoom - zoom)
                    newFrame = True
                if event.key == pygame.K_UP:
                    print("UP arrow key pressed")
                    moveY += moveDis * (initialZoom - zoom)
                    newFrame = True
                if event.key == pygame.K_DOWN:
                    print("DOWN arrow key pressed")
                    moveY += -moveDis * (initialZoom - zoom)
                    newFrame = True
        if newFrame:
            runCpp(moveX, moveY, zoom)
            # ADD, wait for cpp to return 0 then load image to fix maybe??
            try:
                mandelbrot_image = pygame.image.load(ppm_file_path).convert()
            except FileNotFoundError:
                pass
            newFrame = False
            screen.blit(mandelbrot_image, (0, 0))


        pygame.display.flip()
    pygame.quit()
    os.remove("a.exe")



