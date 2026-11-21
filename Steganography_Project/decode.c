#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"
#include "colour.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // Store the stego image filename
    decInfo->stego_image_fname = argv[2];

    // Store the output filename
    decInfo->output_fname = argv[3];
    return e_success;
}
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        return e_failure;
    }
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if (decInfo->fptr_output == NULL)
    {
        perror("fopen");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    // Step 1: Open files
    if (open_decode_files(decInfo) != e_success)
    {
        printf("Unable to open files\n");
        return e_failure;
    }
    printf("Files opened successfully\n");

       // Step 2: Skip BMP header
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    // Step 2: Decode and verify magic string
    if (decode_magic_string(decInfo)!=e_success)
    {
        printf("Magic string decoding failed\n");
        return e_failure;
    }
    printf("Magic string decoded successfully\n");

    // Step 3: Decode secret file extension
    if (decode_secret_file_extn(decInfo)!=e_success)
    {
        printf("Extension decoding failed\n");
        return e_failure;
    }
    printf("Extension decoded successfully\n");

    // Step 4: Decode secret file size
    if (decode_secret_file_size(decInfo)!=e_success)
    {
        printf("File size decoding failed\n");
        return e_failure;
    }
    printf("File size decoded successfully\n");

    // Step 5: Decode secret file data
    if (decode_secret_file_data(decInfo)!=e_success)
    {
        printf("Secret data decoding failed\n");
        return e_failure;
    }
    printf("Secret data decoded successfully\n\n");

    // Step 6: Close files
    printf(BOLD GREEN "-> DECODING SUCCESSFULL <-\n" RESET);
    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);
    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char magic_string[3];

    for (int i = 0;i < 2;i++)
    {
        // Read 8 image bytes
        if (fread(image_buffer, 1, 8, decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }

        // Extract one character from 8 image bytes
        magic_string[i] = decode_byte_from_lsb(image_buffer);
    }
    magic_string[2]='\0';

   //printf("Decoded magic string: %s\n", magic_string);
    // Compare decoded magic string with original magic string
    if (strcmp(magic_string,MAGIC_STRING)==0)
    {
        printf("Magic string decoded successfully\n");
        return e_success;
    }
    else
    {
        printf("Magic string verification failed\n");
        return e_failure;
    }
}

char decode_byte_from_lsb(char *image_buffer)
{
    char data=0;

    for (int i = 0;i < 8;i++)
    {
        char bit = image_buffer[i] & 1;
        data = data|(bit << i);
    }
    return data;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char image_buffer[8];
    for (int i = 0;i < 4;i++)
    {
        if (fread(image_buffer, 1, 8, decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
        decInfo->extn_secret_file[i] = decode_byte_from_lsb(image_buffer);
    }
    decInfo->extn_secret_file[4]='\0';
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[8];
    int size = 0;
    char *ptr = (char *)&size;

    for (int i = 0; i < sizeof(int); i++)
    {
        if (fread(image_buffer, 1, 8,
                  decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
        ptr[i] = decode_byte_from_lsb(image_buffer);
    }
    decInfo->size_secret_file = size;
   // printf("Secret file size decoded: %ld bytes\n", decInfo->size_secret_file);
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char data;

    for (long i = 0; i < decInfo->size_secret_file; i++)
    {
        // Read 8 image bytes
        if (fread(image_buffer, 1, 8, decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
        // Extract one character
        data = decode_byte_from_lsb(image_buffer);
        // Write character into output file
        if (fwrite(&data, 1, 1, decInfo->fptr_output) != 1)
        {
            return e_failure;
        }
    }
    return e_success;
}