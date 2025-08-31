#include <png.h>
#include <stdio.h>
#include <stdlib.h>

void write_PNG_file(char* filename, unsigned char *image_buffer, int width, int height)
{
	FILE *p = fopen(filename, "wb");
	if(!p)
	{
		fprintf(stderr, "Could not open file %s for writing\n", filename);
		return;
	}
	
	png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
	if(!png)
	{
		fprintf(stderr, "Could not allocate write struct\n");
		fclose(p);
		return;
	}
	
	png_infop info = png_create_info_struct(png);
	if(!info)
	{
		fprintf(stderr, "Could not allocate info struct\n");
		png_destroy_write_struct(&png, (png_infopp)NULL);
		fclose(p);
		return;
	}
	
	if(setjmp(png_jmpbuf(png)))
	{
		fprintf(stderr, "Error during png creation\n");
		png_destroy_write_struct(&png, &info);
		fclose(p);
		return;
	}
	
	png_init_io(png, p);
	
	png_set_IHDR(png, info, width, height, 8, PNG_COLOR_TYPE_RGB, 
				 PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
	
	png_write_info(png, info);
	
	for(int i = 0; i < height; i++)
	{
		png_bytep row = &image_buffer[i * width * 3];
		png_write_row(png, row);
	}
	
	png_write_end(png, NULL);
	
	fclose(p);
	png_destroy_write_struct(&png, &info);
}

unsigned char* read_PNG_file(char* filename, int width, int height)
{
	FILE *p = fopen(filename, "rb");
	if(!p)
	{
		fprintf(stderr, "Could not open file %s for writing\n", filename);
		return NULL;
	}
	
	png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
	if(!png)
	{
		fprintf(stderr, "Could not allocate write struct\n");
		fclose(p);
		return NULL;
	}
	
	png_infop info = png_create_info_struct(png);
	if(!info)
	{
		fprintf(stderr, "Could not allocate info struct\n");
		png_destroy_read_struct(&png, (png_infopp)NULL, (png_infopp)NULL);
		fclose(p);
		return NULL;
	}
	
	if(setjmp(png_jmpbuf(png)))
	{
		fprintf(stderr, "Error during png creation\n");
		png_destroy_read_struct(&png, &info, (png_infopp)NULL);
		fclose(p);
		return NULL;
	}
	
	png_init_io(png, p);
	png_read_info(png, info);
	
	// *width = png_get_image_width(png, info);
	// *height = png_get_image_height(png, info);
	png_byte color_type = png_get_color_type(png, info);
	png_byte bit_depth = png_get_bit_depth(png, info);
	
	if(bit_depth == 16)
		png_set_strip_16(png);
	
	if(color_type == PNG_COLOR_TYPE_PALETTE)
		png_set_palette_to_rgb(png);
	
	if(color_type == PNG_COLOR_TYPE_GRAY && bit_depth < 8)
		png_set_expand_gray_1_2_4_to_8(png);
	
	if(png_get_valid(png, info, PNG_INFO_tRNS))
		png_set_tRNS_to_alpha(png);
	
	if(color_type == PNG_COLOR_TYPE_RGB || color_type == PNG_COLOR_TYPE_GRAY || color_type == PNG_COLOR_TYPE_PALETTE)
		png_set_filler(png, 0xFF, PNG_FILLER_AFTER);
	
	if(color_type == PNG_COLOR_TYPE_GRAY || color_type == PNG_COLOR_TYPE_GRAY_ALPHA)
		png_set_gray_to_rgb(png);
	
	png_read_update_info(png, info);
	
	png_bytep *row_pointers = (png_bytep*)malloc(sizeof(png_bytep) * height);
	for(int y = 0; y < height; y++)
		row_pointers[y] = (png_byte*)malloc(png_get_rowbytes(png, info));
	
	png_read_image(png, row_pointers);
	
	unsigned char* data = (unsigned char*)malloc(sizeof(unsigned char) * width * height * 3);
	for(int y = 0; y < height; y++)
	{
		for(int x = 0; x < width; x++)
		{
			png_bytep px = &(row_pointers[y][x * 4]);
			int index = (y * width + x) * 3;
			data[index] = px[0];
			data[index + 1] = px[1];
			data[index + 2] = px[2];
		}
		free(row_pointers[y]);
	}
	free(row_pointers);
	
 	fclose(p);
	return data;
}
