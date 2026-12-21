#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int gray = (image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3;
            image[i][j].rgbtBlue = gray;
            image[i][j].rgbtGreen = gray;
            image[i][j].rgbtRed = gray;
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE tmp;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            int tmpw = width - 1 - j;
            tmp = image[i][j];
            image[i][j] = image[i][tmpw];
            image[i][tmpw] = tmp;
        }
    }
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE tmp[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
           tmp[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width ; j++)
        {
            int count = 0;
            int red = 0;
            int green = 0;
            int blue = 0;

            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    if (i + di >= 0 && i + di < height && j + dj >= 0 && j + dj < width)
                    {
                    blue += tmp[i+di][j+dj].rgbtBlue;
                    red += tmp[i+di][j+dj].rgbtRed;
                    green += tmp[i+di][j+dj].rgbtGreen;
                    count++;
                    }
                }
           }
           int avgRed = red / count;
           int avgBlue = blue / count;
           int avgGreen = green / count;
           image[i][j].rgbtBlue = avgBlue;
           image[i][j].rgbtGreen = avgGreen;
           image[i][j].rgbtRed = avgRed;
        }
    }
}

// Sepia filter
void sepia(int height, int width, RGBTRIPLE image[height][width])
{ 
    RGBTRIPLE tmp[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            tmp[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int sepiablue = round(tmp[i][j].rgbtBlue * .131 + tmp[i][j].rgbtRed * .272 + tmp[i][j].rgbtGreen * .534);

            if (sepiablue > 255)
            {
                sepiablue = 255;
            }
            int sepiagreen = round(tmp[i][j].rgbtBlue * .168 + tmp[i][j].rgbtRed * .349 + tmp[i][j].rgbtGreen * .686);

            if (sepiagreen > 255)
            {
                sepiagreen = 255;
            }
            int sepiared= round(tmp[i][j].rgbtBlue * .189 + tmp[i][j].rgbtRed * .393 + tmp[i][j].rgbtGreen * .769);

            if (sepiared > 255)
            {
                sepiared = 255;
            }
            image[i][j].rgbtBlue = sepiablue;
            image[i][j].rgbtRed = sepiared;
            image[i][j].rgbtGreen = sepiagreen;
        }
    }
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE tmp[height][width];
    int Gx[3][3] =
    {
        {-1, 0, 1},
        {-2, 0, 2},
        {-1, 0, 1}
    };
    int Gy[3][3] =
    {
        {-1, -2, -1},
        {0, 0, 0},
        {1, 2, 1}
    };

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
           tmp[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width ; j++)
        {
            int redGx = 0;
            int redGy = 0;
            int blueGx = 0;
            int blueGy = 0;
            int greenGx = 0;
            int greenGy = 0;
            int R = 0;
            int B = 0;
            int G = 0;
            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    if (i + di >= 0 && i + di < height && j + dj >= 0 && j + dj < width)
                    {
                    blueGx += tmp[i+di][j+dj].rgbtBlue * Gx[di+1][dj+1];
                    blueGy += tmp[i+di][j+dj].rgbtBlue * Gy[di+1][dj+1];
                    greenGx += tmp[i+di][j+dj].rgbtGreen * Gx[di+1][dj+1];
                    greenGy += tmp[i+di][j+dj].rgbtGreen * Gy[di+1][dj+1];
                    redGx += tmp[i+di][j+dj].rgbtRed * Gx[di+1][dj+1];  
                    redGy += tmp[i+di][j+dj].rgbtRed * Gy[di+1][dj+1];
                    }
                }
            }
            R = round(sqrt(redGx*redGx + redGy*redGy));
            if (R > 255)
            {
                R = 255;
            } 
            B = round(sqrt(blueGx*blueGx + blueGy*blueGy));
            if (B > 255)
            {
                B = 255; 
            } 
            G = round(sqrt(greenGx*greenGx + greenGy*greenGy));
            if (G > 255)
            {
                G = 255;
            } 
            image[i][j].rgbtBlue = B;
            image[i][j].rgbtGreen = G;
            image[i][j].rgbtRed = R;
        }
    }
    return;
}