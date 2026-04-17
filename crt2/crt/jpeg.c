#include "jpeg.h"

#include <stdio.h>
#include <stdlib.h>
#include <jpeglib.h>
#include "util.h"

#define JPEG_QUALITY 90

void save_jpeg(const char *filename, const struct renderer *renderer)
{
    FILE *file = fopen(filename, "wb");
    if (file == nullptr)
    {
        perror("error opening jpeg file");
        exit(EXIT_FAILURE);
    }

    struct jpeg_compress_struct cinfo;
    struct jpeg_error_mgr jerr;

    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_compress(&cinfo);

    jpeg_stdio_dest(&cinfo, file);

    const int channels = 3;

    cinfo.image_width = renderer->image_width;
    cinfo.image_height = renderer->image_height;
    cinfo.input_components = channels;
    cinfo.in_color_space = JCS_RGB;

    jpeg_set_defaults(&cinfo);
    jpeg_set_quality(&cinfo, JPEG_QUALITY, TRUE);

    jpeg_start_compress(&cinfo, TRUE);

    unsigned char *row = newarr(unsigned char, channels * renderer->image_width);

    while (cinfo.next_scanline < cinfo.image_height)
    {
        for (size_t x = 0; x < renderer->image_width; x++)
        {
            float r_flt = renderer->r[cinfo.next_scanline * renderer->image_width + x];
            float g_flt = renderer->g[cinfo.next_scanline * renderer->image_width + x];
            float b_flt = renderer->b[cinfo.next_scanline * renderer->image_width + x];

            row[x * channels] = r_flt > 1.0f ? 255 : (unsigned char)(255 * r_flt);
            row[x * channels + 1] = g_flt > 1.0f ? 255 : (unsigned char)(255 * g_flt);
            row[x * channels + 2] = b_flt > 1.0f ? 255 : (unsigned char)(255 * b_flt);
        }

        jpeg_write_scanlines(&cinfo, &row, 1);
    }

    free(row);
    jpeg_finish_compress(&cinfo);
    jpeg_destroy_compress(&cinfo);
    fclose(file);
}
