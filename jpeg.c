#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <jpeglib.h>

unsigned char* read_JPEG_file(char* filename)
{
	struct jpeg_decompress_struct cinfo;
	struct jpeg_error_mgr jerr;
	FILE* infile;
	JSAMPARRAY buffer;
	int row_stride;
	
	if((infile = fopen(filename, "rb")) == NULL)
	{
		fprintf(stderr, "Could not open %s\n", filename);
		return NULL;
	}
	
	cinfo.err = jpeg_std_error(&jerr);
	jpeg_create_decompress(&cinfo);
	jpeg_stdio_src(&cinfo, infile);
	jpeg_read_header(&cinfo, TRUE);
	jpeg_start_decompress(&cinfo);
	
	row_stride = cinfo.output_width * cinfo.output_components;
	buffer = (*cinfo.mem->alloc_sarray)((j_common_ptr) &cinfo, JPOOL_IMAGE, row_stride, 1);
	
	unsigned char *data = (unsigned char*)malloc(sizeof(unsigned char) * cinfo.output_height * cinfo.output_width * 3);
	
	while(cinfo.output_scanline < cinfo.output_height)
	{
		jpeg_read_scanlines(&cinfo, buffer, 1);
		// Aqui buffer tem a linha de pixels
		memcpy(&data[(cinfo.output_scanline - 1) * row_stride], buffer[0], row_stride);
	}
	
	jpeg_finish_decompress(&cinfo);
	jpeg_destroy_decompress(&cinfo);
	fclose(infile);
	return data;
}

void write_JPEG_file(char* filename, int quality, unsigned char *image_buffer, int image_width, int image_height)
{
	struct jpeg_compress_struct cinfo;
	struct jpeg_error_mgr jerr;
	FILE* outfile;
	JSAMPROW row_pointer[1];
	int row_stride;
	
	cinfo.err = jpeg_std_error(&jerr);
	jpeg_create_compress(&cinfo);
	
	if((outfile = fopen(filename, "wb")) == NULL)
	{
		fprintf(stderr, "Could not open %s\n", filename);
		return;
	}
	
	jpeg_stdio_dest(&cinfo, outfile);
	
	cinfo.image_width = image_width;
	cinfo.image_height = image_height;
	cinfo.input_components = 3; // RGB
	cinfo.in_color_space = JCS_RGB;
	
	jpeg_set_defaults(&cinfo);
	jpeg_set_quality(&cinfo, quality, TRUE);
	
	jpeg_start_compress(&cinfo, TRUE);
	
	row_stride = image_width * 3; // 3 pq é RGB
	
	while(cinfo.next_scanline < cinfo.image_height)
	{
		row_pointer[0] = &image_buffer[cinfo.next_scanline * row_stride];
		jpeg_write_scanlines(&cinfo, row_pointer, 1);
	}
	
	jpeg_finish_compress(&cinfo);
	fclose(outfile);
	jpeg_destroy_compress(&cinfo);
}
