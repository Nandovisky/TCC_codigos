#include <avif/avif.h>
#include <stdio.h>
#include <stdlib.h>

void write_AVIF_file(char* filename, unsigned char *image_buffer, int width, int height, int compressionRate)
{
	if(width > 8192 || height > 4352)
	{
		fprintf(stderr, "Imagem maior que o limite suportado.\n");
		return;
	}
	
	avifImage *image = avifImageCreate(width, height, 8, AVIF_PIXEL_FORMAT_YUV444);
	if(!image)
	{
		fprintf(stderr, "Failed to create AVIF image\n");
		return;
	}
	avifImageAllocatePlanes(image, AVIF_PLANES_YUV /*| AVIF_PLANES_A*/);
			
	avifRGBImage rgb;
	avifRGBImageSetDefaults(&rgb, image);
	rgb.format = AVIF_RGB_FORMAT_RGB;
	rgb.depth = 8;
	rgb.rowBytes = width * 3;
	rgb.pixels = image_buffer;
	avifResult conversionResult = avifImageRGBToYUV(image, &rgb);
	if(conversionResult != AVIF_RESULT_OK)
	{
		fprintf(stderr, "Erro ao converter RGB para YUV: %s\n", avifResultToString(conversionResult));
		avifImageDestroy(image);
		return;
	}

	avifRWData output = AVIF_DATA_EMPTY;
	
	avifEncoder *encoder = avifEncoderCreate();
	if(!encoder)
	{
		fprintf(stderr, "Failed to create AVIF encoder\n");
		avifImageDestroy(image);
		return;
	}
	
	encoder->maxThreads = 1;
	encoder->speed = 8;
	encoder->minQuantizer = compressionRate;
	encoder->maxQuantizer = compressionRate;
	
	avifResult result = avifEncoderAddImage(encoder, image, 0, 0);
	if(result != AVIF_RESULT_OK)
	{
		fprintf(stderr, "Erro ao adicionar imagem ao encoder: %s\n", avifResultToString(result));
	}
	else
	{
		result = avifEncoderFinish(encoder, &output);
		if(result != AVIF_RESULT_OK)
		{
			fprintf(stderr, "Erro ao finalizar o encoder: %s\n", avifResultToString(result));
		}
		else
		{
			FILE* file = fopen(filename, "wb");
			if(file)
			{
				fwrite(output.data, 1, output.size, file);
				fclose(file);
				printf("Imagem AVIF escrita com sucesso: %s\n", filename);
			}
			else
				fprintf(stderr, "Erro ao abrir o arquivo para escrever: %s\n", filename);
		}
	}
	
	avifRWDataFree(&output);
	avifEncoderDestroy(encoder);
	avifImageDestroy(image);
}

unsigned char clip(int value)
{
	return (value < 0) ? 0 : ((value > 255) ? 255 : value);
}

void yuv_to_rgb(unsigned char y, unsigned char u, unsigned char v, unsigned char *r, unsigned char *g, unsigned char *b)
{
	int c = y - 16;
	int d = u - 128;
	int e = v - 128;
	
	*r = (unsigned char)(clip((298 * c           + 409 * e + 128) >> 8));
	*g = (unsigned char)(clip((298 * c - 100 * d - 208 * e + 128) >> 8));
	*b = (unsigned char)(clip((298 * c + 516 * d           + 128) >> 8));
}

unsigned char* read_AVIF_file(const char *filename, int width, int height, int channels)
{
    avifDecoder *decoder = avifDecoderCreate();
    avifResult result = avifDecoderSetIOFile(decoder, filename);
    if (result != AVIF_RESULT_OK) {
        fprintf(stderr, "Erro ao abrir o arquivo AVIF: %s\n", avifResultToString(result));
        avifDecoderDestroy(decoder);
        return NULL;
    }

    result = avifDecoderParse(decoder);
    if (result != AVIF_RESULT_OK) {
        fprintf(stderr, "Erro ao analisar o arquivo AVIF: %s\n", avifResultToString(result));
        avifDecoderDestroy(decoder);
        return NULL;
    }
	
    result = avifDecoderNextImage(decoder);
    if (result != AVIF_RESULT_OK) {
        fprintf(stderr, "Erro ao decodificar a imagem AVIF: %s\n", avifResultToString(result));
        avifDecoderDestroy(decoder);
        return NULL;
    }

    avifImage *image = decoder->image;
    // *width = image->width;
    // *height = image->height;
    // *channels = (image->yuvFormat == AVIF_PIXEL_FORMAT_YUV444) ? 3 : 1;

    int size = width * height * channels;
    unsigned char *data = malloc(size);

    // Copiar os dados de pixel da imagem AVIF para o array data
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = (y * width + x) * channels;
            	yuv_to_rgb(image->yuvPlanes[AVIF_CHAN_Y][y * image->yuvRowBytes[AVIF_CHAN_Y] + x],
                           image->yuvPlanes[AVIF_CHAN_U][y * image->yuvRowBytes[AVIF_CHAN_U] + x],
                           image->yuvPlanes[AVIF_CHAN_V][y * image->yuvRowBytes[AVIF_CHAN_V] + x],
                           &data[index], &data[index + 1], &data[index + 2]);
        }
    }

    avifDecoderDestroy(decoder);
    return data;
}

