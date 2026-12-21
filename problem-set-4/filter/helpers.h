#include "bmp.h"

void grayscale(int height, int width, RGBTRIPLE image[height][width]); // Convert image to grayscale
void reflect(int height, int width, RGBTRIPLE image[height][width]); // Reflect image horizontally 
void edges(int height, int width, RGBTRIPLE image[height][width]); // Detect edges
void blur(int height, int width, RGBTRIPLE image[height][width]); // Blur image
void sepia(int height, int width, RGBTRIPLE image[height][width]); // serpia filter

