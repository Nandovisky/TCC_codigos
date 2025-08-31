#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bmp.c"
#include "avif.c"
#include "png.c"
#include "jpeg.c"
#include "ssim.c"
#include "ppm.c"

void print_pixel(unsigned char *imagem, int pixel, char* nome)
{
	printf("IMAGEM %s, PIXEL %d : (%d, %d, %d)\n", nome, pixel, imagem[pixel * 3], imagem[pixel * 3 + 1], imagem[pixel * 3 + 2]);
}

void change_extension(const char* directory, const char* filename, const char* new_extension, char* new_filename)
{
	sprintf(new_filename, "%s/%s", directory, filename);
	
	char* dot = strrchr(new_filename, '.');
	if(dot != NULL)
	{
		strcpy(dot, new_extension);
	}
	else
	{
		strcat(new_filename, new_extension);
	}
}

int main()
{
	char* pasta = "imagens";
	char* nomes[] = {"artificial", "big_building", "big_tree", "bridge", "cathedral", "deer", "fireworks", "flower_foveon", "hdr", "leaves_iso_200", "leaves_iso_1600", "nightshot_iso_100", "nightshot_iso_1600", "spider_web"};
	int num_nomes = sizeof(nomes) / sizeof(nomes[0]);
	FILE* ssim = fopen("Valores_SSIM.txt", "w");
	fprintf(ssim, "Nome imagem, SSIM_JPEG, SSIM_PNG, SSIM_AVIF, SSIM_BMP\n");
	
	for(int i = 0; i < num_nomes; i++)
	{
		char nome_imagem[256];
		int width;
		int height;
		int max_val;
		
		change_extension(pasta, nomes[i], ".ppm", nome_imagem);
		unsigned char *image_buffer = read_PPM_file(nome_imagem, &width, &height, &max_val);
		
		if(!image_buffer)
		{
			printf("Erro ao carregar a imagem\n");
			return -1;
		}
		
		change_extension(pasta, nomes[i], ".jpeg", nome_imagem);
		for(int compressionRate = 0; compressionRate <= 100; compressionRate += 10)
		{
			char* nome_jpeg[256];
			char* numero[10];
			strncpy(nome_jpeg, nome_imagem, 256);
			sprintf(numero, "_%d.jpeg", compressionRate);
			change_extension(pasta, nomes[i], numero, nome_jpeg);
			write_JPEG_file(nome_jpeg, compressionRate, image_buffer, width, height);
			printf("Imagem %s escrita com sucesso\n", nome_jpeg);
		}
		change_extension(pasta, nomes[i], ".png", nome_imagem);
		//write_PNG_file(nome_imagem, image_buffer, width, height);
		change_extension(pasta, nomes[i], ".avif", nome_imagem);
		for(int compressionRate = 0; compressionRate <= 100; compressionRate += 10)
		{
			char* nome_avif[256];
			char* numero[10];
			strncpy(nome_avif, nome_imagem, 256);
			sprintf(numero, "_%d.avif", compressionRate);
			change_extension(pasta, nomes[i], numero, nome_avif);
			write_AVIF_file(nome_avif, image_buffer, width, height, compressionRate);
			printf("Imagem %s escrita com sucesso\n", nome_avif);
		}
		change_extension(pasta, nomes[i], ".bmp", nome_imagem);
		//write_BMP_file(nome_imagem, image_buffer, width, height);
		
		//free(image_buffer);
		
		change_extension(pasta, nomes[i], ".jpeg", nome_imagem);
		unsigned char *imagem_jpeg = read_JPEG_file(nome_imagem);
		change_extension(pasta, nomes[i], ".png", nome_imagem);
		unsigned char *imagem_png = read_PNG_file(nome_imagem, width, height);
		change_extension(pasta, nomes[i], ".avif", nome_imagem);
		unsigned char *imagem_avif = read_AVIF_file(nome_imagem, width, height, 3);
		change_extension(pasta, nomes[i], ".bmp", nome_imagem);
		unsigned char *imagem_bmp = read_BMP_file(nome_imagem, width, height, 3);
		
		if (!imagem_bmp || !imagem_jpeg || !imagem_png) {
		    printf("Erro ao carregar as imagens.\n");
		    return -1;
		}
		
		/*
		printf("Verificando q as imagens tao funcionando\n");
		print_pixel(imagem_jpeg, 800 * 600 - 1, "JPEG");
		print_pixel(imagem_png, 800 * 600 - 1, "PNG");
		print_pixel(imagem_avif, 800 * 600 - 1, "AVIF");
		print_pixel(imagem_bmp, 800 * 600 - 1, "BMP");
		*/

		printf("Calculando SSIM JPEG\n");
		double ssim_value_jpeg = calculate_ssim(image_buffer, imagem_jpeg, width, height, 3);
		printf("Calculando SSIM PNG\n");
		double ssim_value_png = calculate_ssim(image_buffer, imagem_png, width, height, 3);
		printf("Calculando SSIM AVIF\n");
		double ssim_value_avif = (imagem_avif)? calculate_ssim(image_buffer, imagem_avif, width, height, 3) : 0;
		printf("Calculando SSIM BMP\n"); // 33
		double ssim_value_bmp = calculate_ssim(image_buffer, imagem_bmp, width, height, 3);

		printf("SSIM JPEG: %f\n", ssim_value_jpeg);
		printf("SSIM PNG: %f\n", ssim_value_png);
		printf("SSIM AVIF: %f\n", ssim_value_avif);
		printf("SSIM BMP: %f\n", ssim_value_bmp);
		
		fprintf(ssim, "%s, %f, %f, %f, %f\n", nome_imagem, ssim_value_jpeg, ssim_value_png, ssim_value_avif, ssim_value_bmp);
	}
	
	fclose(ssim);
	return 0;
}
