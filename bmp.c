#ifndef WRITE_BMP_H
#define WRITE_BMP_H

#include <stdio.h>
#include <stdlib.h>
#include "libbmp/libbmp.h"

void write_BMP_file(const char *filename, unsigned char *rgb_data, int width, int height)
{
    bmp_img img;
    bmp_img_init_df(&img, width, height);
    img.img_header.biHeight = -height;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = (y * width + x) * 3;
            bmp_pixel_init(&img.img_pixels[y][x], rgb_data[index], rgb_data[index + 1], rgb_data[index + 2]);
        }
    }

    bmp_img_write(&img, filename);
    bmp_img_free(&img);
}


#pragma pack(push, 1) // Alinhar a estrutura para 1 byte
typedef struct {
    unsigned short bfType;
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;
} BITMAPFILEHEADER;

typedef struct {
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
} BITMAPINFOHEADER;
#pragma pack(pop)

unsigned char* read_BMP_file(const char *filename, int width, int height, int channels) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Erro ao abrir o arquivo BMP.\n");
        return NULL;
    }

    BITMAPFILEHEADER fileHeader;
    fread(&fileHeader, sizeof(BITMAPFILEHEADER), 1, file);

    if (fileHeader.bfType != 0x4D42) { // Verifica se é um arquivo BMP
        fprintf(stderr, "Arquivo não é um BMP válido.\n");
        fclose(file);
        return NULL;
    }

    BITMAPINFOHEADER infoHeader;
    fread(&infoHeader, sizeof(BITMAPINFOHEADER), 1, file);

    // *width = infoHeader.biWidth;
    // *height = infoHeader.biHeight;
    // *channels = infoHeader.biBitCount / 8;

    int size = width * height * channels;
    unsigned char *data = (unsigned char*)malloc(size);

    fseek(file, fileHeader.bfOffBits, SEEK_SET);
    fread(data, 1, size, file);

    fclose(file);
    
    for(int i = 0; i < size; i += 3)
    {
    	unsigned char temp = data[i];
    	data[i] = data[i + 2];
    	data[i + 2] = temp;
    }

    return data;
}

#endif
