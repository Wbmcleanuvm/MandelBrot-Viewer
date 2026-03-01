import pygame
import os
from subprocess import Popen, PIPE, check_output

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
                mouseX = mouseLoc[0]
                mouseY = mouseLoc[1]


        screen.blit(mandelbrot_image, (0, 0))

        pygame.display.flip()


    pygame.quit()



