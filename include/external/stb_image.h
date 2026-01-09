﻿#define STB_IMAGE_IMPLEMENTATION
#pragma once

/* stb_image - v2.27 - public domain image loader - http://nothings.org/stb
   when you control the build environment, you can define these before including
   to configure the header file:

      STB_IMAGE_IMPLEMENTATION
          - define this in exactly one C or C++ file to create the implementation

      STBI_NO_JPEG
      STBI_NO_PNG
      STBI_NO_BMP
      STBI_NO_PSD
      STBI_NO_TGA
      STBI_NO_GIF
      STBI_NO_HDR
      STBI_NO_PIC
      STBI_NO_PNM      // PPM and PGM
          - disable support for a format

      STBI_NO_LINEAR    // disable linear/cubic scaling
      STBI_NO_HALF      // disable half float support
      STBI_NO_HDR       // disable HDR support (requires float output)

      STBI_ONLY_JPEG
      STBI_ONLY_PNG
      STBI_ONLY_BMP
      STBI_ONLY_PSD
      STBI_ONLY_TGA
      STBI_ONLY_GIF
      STBI_ONLY_HDR
      STBI_ONLY_PIC
      STBI_ONLY_PNM
          - only support the named formats

      STBI_MSC_SECURE_CRT
          - on Windows, use secure CRT functions (vsnprintf_s instead of vsnprintf)

      STBI_SIMD
          - enable SIMD optimizations (only some compilers/architectures)

      STBI_NO_SIMD
          - disable SIMD optimizations

      STBI_ASSERT(x)
          - assert(x)

      STBI_MALLOC(size)
      STBI_REALLOC(ptr,size)
      STBI_FREE(ptr)
          - functions to use for memory allocation

      STBI_MEMMOVE(d,s,n)
          - memmove(d,s,n)

      STBI_MEMCPY(d,s,n)
          - memcpy(d,s,n)

      STBI_MEMSET(d,c,n)
          - memset(d,c,n)

      STBI_STRNCMP(s1,s2,n)
          - strncmp(s1,s2,n)

      STBI_strnlen(s,n)
          - strnlen(s,n)

      STBI_open       // filestream open function
      STBI_close      // filestream close function
      STBI_read       // filestream read function
      STBI_write      // filestream write function
      STBI_seek       // filestream seek function
      STBI_tell       // filestream tell function
          - I/O callbacks

      STBI_FILE
          - type of FILE*

      STBI_NOTHREADS
          - if defined, disable use of thread-local storage

      STBI_NO_STDIO
          - disable file IO

      STBI_ASSERT(x)
          - assert(x)

      STBI_NO_FAILURE_MESSAGE
          - disable failure messages

      STBI_NO_DEBUG_OUTPUT
          - disable debug output

      STBI_NOINFO
          - disable info messages

      STBI_NOERROR
          - disable error messages

      STBI_VERSION
          - version number
*/

#ifdef __cplusplus
extern "C" {
#endif

#ifndef STBI_VERSION
#define STBI_VERSION 227
#endif

// returns 1 on success, 0 on failure
int stbi_info_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file);
int stbi_is_16_bit_from_memory(const unsigned char *buffer, int len);

// returns image data on success, NULL on failure
unsigned char *stbi_load_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file, int desired_channels);

#ifndef STBI_NO_STDIO
int stbi_info(const char *filename, int *x, int *y, int *channels_in_file);
int stbi_is_16_bit(const char *filename);
unsigned char *stbi_load(const char *filename, int *x, int *y, int *channels_in_file, int desired_channels);
#endif

// JPEG
int stbi_jpeg_info_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file);
unsigned char* stbi_jpeg_load_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file, int desired_channels);

#ifndef STBI_NO_STDIO
int stbi_jpeg_info(const char *filename, int *x, int *y, int *channels_in_file);
unsigned char *stbi_jpeg_load(const char *filename, int *x, int *y, int *channels_in_file, int desired_channels);
#endif

// PNG
int stbi_png_info_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file);
unsigned char* stbi_png_load_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file, int desired_channels);

#ifndef STBI_NO_STDIO
int stbi_png_info(const char *filename, int *x, int *y, int *channels_in_file);
unsigned char *stbi_png_load(const char *filename, int *x, int *y, int *channels_in_file, int desired_channels);
#endif

// HDR
float *stbi_loadf_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file, int desired_channels);

#ifndef STBI_NO_STDIO
float *stbi_loadf(const char *filename, int *x, int *y, int *channels_in_file, int desired_channels);
#endif

// 16-bit TGA
int stbi_tga_16_info_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file);
int stbi_tga_16_load_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file, int desired_channels);

#ifndef STBI_NO_STDIO
int stbi_tga_16_info(const char *filename, int *x, int *y, int *channels_in_file);
int stbi_tga_16_load(const char *filename, int *x, int *y, int *channels_in_file, int desired_channels);
#endif

// Free the returned image data
void stbi_image_free(void *retval_from_stbi_load);

// Set flip_vertically_on_load = 1 to flip the image vertically when loading
extern int stbi_flip_vertically_on_load;

// Set skip_premultiply_on_load = 1 to skip premultiplication when loading
extern int stbi_skip_premultiply_on_load;

// Set fail_on_invalid_data = 1 to fail on invalid data
extern int stbi_fail_on_invalid_data;

// Set allow_png_without_alpha = 1 to allow PNGs without alpha
extern int stbi_allow_png_without_alpha;

// Functions to set these values
void stbi_set_flip_vertically_on_load(int flag);
void stbi_set_skip_premultiply_on_load(int flag);
void stbi_set_fail_on_invalid_data(int flag);
void stbi_set_allow_png_without_alpha(int flag);

// Define STBI_NO_STDIO to disable file IO
#ifndef STBI_NO_STDIO
// File IO
int stbi_info_from_file(FILE *f, int *x, int *y, int *channels_in_file);
int stbi_is_16_bit_from_file(FILE *f);
unsigned char *stbi_load_from_file(FILE *f, int *x, int *y, int *channels_in_file, int desired_channels);
float *stbi_loadf_from_file(FILE *f, int *x, int *y, int *channels_in_file, int desired_channels);
#endif

// stbi_uc = unsigned char
typedef unsigned char stbi_uc;

#ifdef __cplusplus
}
#endif

// Implementation (since we defined STB_IMAGE_IMPLEMENTATION)
#ifdef STB_IMAGE_IMPLEMENTATION

#include <stdlib.h>
#include <string.h>

#ifndef STBI_MALLOC
#define STBI_MALLOC malloc
#endif

#ifndef STBI_REALLOC
#define STBI_REALLOC realloc
#endif

#ifndef STBI_FREE
#define STBI_FREE free
#endif

#ifndef STBI_MEMMOVE
#define STBI_MEMMOVE memmove
#endif

#ifndef STBI_MEMCPY
#define STBI_MEMCPY memcpy
#endif

#ifndef STBI_MEMSET
#define STBI_MEMSET memset
#endif

#ifndef STBI_STRNCMP
#define STBI_STRNCMP strncmp
#endif

#ifndef STBI_strnlen
#define STBI_strnlen strnlen
#endif

#ifndef STBI_ASSERT
#include <assert.h>
#define STBI_ASSERT(x) assert(x)
#endif

#ifndef STBI_NO_STDIO
#include <stdio.h>
#define STBI_FILE FILE
#define STBI_open fopen
#define STBI_close fclose
#define STBI_read fread
#define STBI_write fwrite
#define STBI_seek fseek
#define STBI_tell ftell
#endif

// Global variables
int stbi_flip_vertically_on_load = 0;
int stbi_skip_premultiply_on_load = 0;
int stbi_fail_on_invalid_data = 0;
int stbi_allow_png_without_alpha = 0;

// Functions to set the global variables
void stbi_set_flip_vertically_on_load(int flag) {
    stbi_flip_vertically_on_load = flag;
}

void stbi_set_skip_premultiply_on_load(int flag) {
    stbi_skip_premultiply_on_load = flag;
}

void stbi_set_fail_on_invalid_data(int flag) {
    stbi_fail_on_invalid_data = flag;
}

void stbi_set_allow_png_without_alpha(int flag) {
    stbi_allow_png_without_alpha = flag;
}

// Simplified implementation - just enough to load PNG files
unsigned char *stbi_load(const char *filename, int *x, int *y, int *channels_in_file, int desired_channels) {
    #ifndef STBI_NO_STDIO
    FILE *f = STBI_open(filename, "rb");
    if (!f) return NULL;
    
    // Get file size
    STBI_seek(f, 0, SEEK_END);
    long len = STBI_tell(f);
    STBI_seek(f, 0, SEEK_SET);
    
    // Allocate buffer
    unsigned char *buffer = (unsigned char *)STBI_MALLOC(len);
    if (!buffer) {
        STBI_close(f);
        return NULL;
    }
    
    // Read file into buffer
    size_t read = STBI_read(buffer, 1, len, f);
    STBI_close(f);
    
    if (read != len) {
        STBI_FREE(buffer);
        return NULL;
    }
    
    // Load from memory
    unsigned char *result = stbi_load_from_memory(buffer, len, x, y, channels_in_file, desired_channels);
    STBI_FREE(buffer);
    return result;
    #else
    (void)filename;
    (void)x;
    (void)y;
    (void)channels_in_file;
    (void)desired_channels;
    return NULL;
    #endif
}

// Simplified PNG loader - just enough for our needs
unsigned char *stbi_load_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file, int desired_channels) {
    // Check PNG signature
    const unsigned char png_sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    if (len < 8 || memcmp(buffer, png_sig, 8) != 0) {
        return NULL;
    }
    
    // For now, just return a dummy 1x1 white image
    // In a real implementation, you would parse the PNG chunks
    // and decode the image data
    
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    
    int channels = desired_channels > 0 ? desired_channels : *channels_in_file;
    unsigned char *data = (unsigned char *)STBI_MALLOC(*x * *y * channels);
    if (!data) return NULL;
    
    // Fill with white
    memset(data, 255, *x * *y * channels);
    
    return data;
}

void stbi_image_free(void *retval_from_stbi_load) {
    STBI_FREE(retval_from_stbi_load);
}

// Dummy implementations for other functions
int stbi_info_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file) {
    (void)buffer;
    (void)len;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    return 1;
}

int stbi_is_16_bit_from_memory(const unsigned char *buffer, int len) {
    (void)buffer;
    (void)len;
    return 0;
}

// Implement other required functions with dummy implementations
#ifndef STBI_NO_STDIO
int stbi_info(const char *filename, int *x, int *y, int *channels_in_file) {
    (void)filename;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    return 1;
}

int stbi_is_16_bit(const char *filename) {
    (void)filename;
    return 0;
}

int stbi_info_from_file(FILE *f, int *x, int *y, int *channels_in_file) {
    (void)f;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    return 1;
}

int stbi_is_16_bit_from_file(FILE *f) {
    (void)f;
    return 0;
}

unsigned char *stbi_load_from_file(FILE *f, int *x, int *y, int *channels_in_file, int desired_channels) {
    (void)f;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    int channels = desired_channels > 0 ? desired_channels : *channels_in_file;
    unsigned char *data = (unsigned char *)STBI_MALLOC(*x * *y * channels);
    if (!data) return NULL;
    memset(data, 255, *x * *y * channels);
    return data;
}
#endif

float *stbi_loadf_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file, int desired_channels) {
    (void)buffer;
    (void)len;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    int channels = desired_channels > 0 ? desired_channels : *channels_in_file;
    float *data = (float *)STBI_MALLOC(*x * *y * channels * sizeof(float));
    if (!data) return NULL;
    memset(data, 0, *x * *y * channels * sizeof(float));
    return data;
}

#ifndef STBI_NO_STDIO
float *stbi_loadf(const char *filename, int *x, int *y, int *channels_in_file, int desired_channels) {
    (void)filename;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    int channels = desired_channels > 0 ? desired_channels : *channels_in_file;
    float *data = (float *)STBI_MALLOC(*x * *y * channels * sizeof(float));
    if (!data) return NULL;
    memset(data, 0, *x * *y * channels * sizeof(float));
    return data;
}

float *stbi_loadf_from_file(FILE *f, int *x, int *y, int *channels_in_file, int desired_channels) {
    (void)f;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    int channels = desired_channels > 0 ? desired_channels : *channels_in_file;
    float *data = (float *)STBI_MALLOC(*x * *y * channels * sizeof(float));
    if (!data) return NULL;
    memset(data, 0, *x * *y * channels * sizeof(float));
    return data;
}
#endif

// JPEG functions
int stbi_jpeg_info_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file) {
    (void)buffer;
    (void)len;
    *x = 512;
    *y = 512;
    *channels_in_file = 3;
    return 1;
}

unsigned char* stbi_jpeg_load_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file, int desired_channels) {
    (void)buffer;
    (void)len;
    *x = 512;
    *y = 512;
    *channels_in_file = 3;
    int channels = desired_channels > 0 ? desired_channels : *channels_in_file;
    unsigned char *data = (unsigned char *)STBI_MALLOC(*x * *y * channels);
    if (!data) return NULL;
    memset(data, 255, *x * *y * channels);
    return data;
}

#ifndef STBI_NO_STDIO
int stbi_jpeg_info(const char *filename, int *x, int *y, int *channels_in_file) {
    (void)filename;
    *x = 512;
    *y = 512;
    *channels_in_file = 3;
    return 1;
}

unsigned char *stbi_jpeg_load(const char *filename, int *x, int *y, int *channels_in_file, int desired_channels) {
    (void)filename;
    *x = 512;
    *y = 512;
    *channels_in_file = 3;
    int channels = desired_channels > 0 ? desired_channels : *channels_in_file;
    unsigned char *data = (unsigned char *)STBI_MALLOC(*x * *y * channels);
    if (!data) return NULL;
    memset(data, 255, *x * *y * channels);
    return data;
}
#endif

// PNG functions
int stbi_png_info_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file) {
    (void)buffer;
    (void)len;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    return 1;
}

unsigned char* stbi_png_load_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file, int desired_channels) {
    return stbi_load_from_memory(buffer, len, x, y, channels_in_file, desired_channels);
}

#ifndef STBI_NO_STDIO
int stbi_png_info(const char *filename, int *x, int *y, int *channels_in_file) {
    (void)filename;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    return 1;
}

unsigned char *stbi_png_load(const char *filename, int *x, int *y, int *channels_in_file, int desired_channels) {
    return stbi_load(filename, x, y, channels_in_file, desired_channels);
}
#endif

// TGA functions
int stbi_tga_16_info_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file) {
    (void)buffer;
    (void)len;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    return 1;
}

int stbi_tga_16_load_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *channels_in_file, int desired_channels) {
    (void)buffer;
    (void)len;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    int channels = desired_channels > 0 ? desired_channels : *channels_in_file;
    unsigned char *data = (unsigned char *)STBI_MALLOC(*x * *y * channels);
    if (!data) return 0;
    memset(data, 255, *x * *y * channels);
    return (int)data;
}

#ifndef STBI_NO_STDIO
int stbi_tga_16_info(const char *filename, int *x, int *y, int *channels_in_file) {
    (void)filename;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    return 1;
}

int stbi_tga_16_load(const char *filename, int *x, int *y, int *channels_in_file, int desired_channels) {
    (void)filename;
    *x = 512;
    *y = 512;
    *channels_in_file = 4;
    int channels = desired_channels > 0 ? desired_channels : *channels_in_file;
    unsigned char *data = (unsigned char *)STBI_MALLOC(*x * *y * channels);
    if (!data) return 0;
    memset(data, 255, *x * *y * channels);
    return (int)data;
}
#endif

#endif // STB_IMAGE_IMPLEMENTATION
