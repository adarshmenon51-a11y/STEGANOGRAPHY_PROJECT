#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

typedef struct _DecodeInfo
{
    char *stego_image_fname;
    FILE *fptr_stego_image;

    char *output_fname;
    FILE *fptr_output;

    char extn_secret_file[5];
    long size_secret_file;

} DecodeInfo;

// Read and validate the command-line arguments for decoding
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);


// Open the stego image and output secret file
Status open_decode_files(DecodeInfo *decInfo);


// Decode the magic string from the stego image
Status decode_magic_string(DecodeInfo *decInfo);


// Decode the secret file extension from the stego image
Status decode_secret_file_extn(DecodeInfo *decInfo);


// Decode the size of the secret file from the stego image
Status decode_secret_file_size(DecodeInfo *decInfo);

// Extract one character from 8 image bytes
char decode_byte_from_lsb(char *image_buffer);

// Decode the secret file data from the stego image
Status decode_secret_file_data(DecodeInfo *decInfo);

// Perform the complete decoding process by calling all decoding functions
Status do_decoding(DecodeInfo *decInfo);

#endif