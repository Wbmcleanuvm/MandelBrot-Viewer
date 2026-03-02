import pygame
import os
import platform
import subprocess
from subprocess import Popen, PIPE, check_output

def runCpp(mouseLoc, moveX, zoom):
    # Create a.exe (Windows implementation)
    #subprocess.check_output("g++ -std=c++17 Fractal.cpp",stdin=None,stderr=subprocess.STDOUT,shell=True)
    if (mouseLoc[0] > 500):
        moveX += 5
    elif mouseLoc[0] < 500:
        moveX += -5
    else:
        moveX += 0.0
    Popen(f'a.exe {moveX} {mouseLoc[1]} {zoom}', shell=True)
    return moveX

    #if platform.system() == 'Windows':
        #sends mouseX and mouseY respectively


def runPyGame():
    pygame.init()
    subprocess.check_output("g++ -std=c++17 Fractal.cpp",stdin=None,stderr=subprocess.STDOUT,shell=True)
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

    moveX = 0.0
    zoom = 4.0
    newFrame = False
    running = True
    while running:
        for event in pygame.event.get():
            if event.type == pygame.MOUSEBUTTONUP:
                mouseLoc = event.pos
                moveX = runCpp(mouseLoc, moveX,zoom)
                #print(f"x:{mouseLoc[0]}? y:{mouseLoc[1]}?")
                print(moveX)
                #send x and y cord to cpp
                newFrame = True
            if event.type == pygame.KEYDOWN:
                if event.key == pygame.K_z:
                    moveX = runCpp(mouseLoc, moveX,zoom)
                    zoom -= .25
                    print(zoom)
                    newFrame = True
        if event.type == pygame.QUIT:
                running = False

        #rerender mandelbrot if computation is done
        if newFrame:
            try:
                mandelbrot_image = pygame.image.load(ppm_file_path)
                mandelbrot_image = mandelbrot_image.convert()
                newFrame = False
            except FileNotFoundError:
                pass
                # print(f"New Image being processed")

        screen.blit(mandelbrot_image, (0, 0))

        pygame.display.flip()
    pygame.quit()
    os.remove("a.exe")




