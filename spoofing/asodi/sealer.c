#include <stdio.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

int main( int argc, char **argv){
    int width, height, channels;

    unsigned char *img = stbi_load( argv[1], &width, &height, &channels, 0);
    if(!img){
        printf(stderr, "Failed to load %s \n", argv[1]);
    }
    stbi_write_png( argv[2], width, height, channels, img, width * channels);
    stbi_free(img);
    return 0;

}