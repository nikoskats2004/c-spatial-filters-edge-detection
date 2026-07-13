/*
  ------------------------------------------------------------
  ANSI C IMAGE PROCESSING TEMPLATE USING DIP LIBRARY
  by D.K. Iakovidis
  ------------------------------------------------------------
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "dip.h"			

unsigned char **processImage(unsigned char **inputImage, int rows, int columns);
unsigned char **processFIR(unsigned char **inputImage, int rows, int columns);
//unsigned char **processSobel(unsigned char **inputImage, int rows, int columns);

int main(void)
{
     unsigned char *inputFilename = "image268x324.raw",
                   *outputFilename = "image268x324out.raw";
     int rows = 324, 
         columns = 268;
         
     unsigned char **inputImage, **outputImage;

     inputImage = allocateImage(rows, columns);     
     
     inputImage = loadImage(inputFilename, rows, columns);
     
     outputImage = processFIR(inputImage, rows, columns);
     //outputImage = processSobel(inputImage, rows, columns);
     
     saveImage(outputFilename, outputImage, rows, columns);    
     deallocateImage(inputImage, rows);
     deallocateImage(outputImage, rows);      

     return 0;
}


unsigned char **processImage(unsigned char **inputImage, int rows, int columns)
{
     int i,j;
     unsigned char **outputImage = allocateImage(rows, columns);
     
     for (i = 0; i < rows; i++)
     {
         for (j = 0; j < columns; j++)
         {
             outputImage[i][j] = inputImage[i][j];
         }
     }
     return outputImage;
}

unsigned char **processFIR(unsigned char **inputImage, int rows, int columns)
{
     int k,l,i,j;
     double sum;
     unsigned char **outputImage = allocateImage(rows, columns);
     double w[3][3] = { {1.0/9, 1.0/9, 1.0/9},
     					{1.0/9, 1.0/9, 1.0/9},
						{1.0/9, 1.0/9, 1.0/9} };

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < columns; j++)
        {
         	sum = 0.0;
         	
         	for (k = 0; k < 3; k++)
     		{
         		for (l = 0; l < 3; l++)
         		{
             		sum += inputImage [i+k-1] [j+l-1] * w[k][l];
         		}
     		}
     		if (sum > 255) sum = 255;
     		if (sum <0) sum = 0;
     		
     		outputImage [i][j] = (unsigned char) sum;
     	}
 	}
     return outputImage;
 }
     
unsigned char **processSobel(unsigned char **inputImage, int rows, int columns)
{
     int k,l,i,j;
     double sum, sumx,sumy;
     unsigned char **outputImage = allocateImage(rows, columns);
     double wx[3][3] = { {-1.0, -1.0, -1.0},
     					{0.0, 0.0, 0.0},
						{1.0, 1.0, 1.0} };
	double wy[3][3] = { {-1.0, 0.0, -1.0},
     					{-1.0, 0.0, -1.0},
						{-1.0, 0.0, -1.0}};


    for (i = 1; i < rows -1; i++)
    {
        for (j = 1; j < columns - 1; j++)
        {
         	sum = 0.0;
         	sumx = 0.0;
         	sumy = 0.0;
         	
         	for (k = 0; k < 3; k++)
     		{
         		for (l = 0; l < 3; l++)
         		{
             		sumx += inputImage [i+k-1] [j+l-1] * wx[k][l]; /*Filtro basei tou pinaka sthn askisi*/
             		sumy += inputImage [i+k-1] [j+l-1] * wy[k][l]; /*Filtro basei tou pinaka sthn askisi*/
         		}
     		}
     		
			if (sumx > 255) sumx = 255;
     		if (sumx <0) sumx = 0;
     		if (sumy > 255) sumy = 255;
     		if (sumy <0) sumy = 0;
			sum =   sqrt((sumx*sumx)+ (sumy*sumy)) ; //tetragoniki riza
			
			
			if (sum > 255) sum = 255;
     		if (sum <0) sum = 0;
     		
     		outputImage [i][j] = (unsigned char) sum;
     	}
 	}
     return outputImage;
 }
     
     
     
