#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include "colour.h"

// read and validate encode arguments
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2],".bmp")!=NULL)
    {
        printf("Source file is Valid!\n");
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("Source file is incorrect\n");
        return e_failure;
    }
    if(strstr(argv[3],".txt")!=NULL)
{
    printf("Secret file is Valid!\n");
    encInfo->secret_fname = argv[3];

    // Extract secret file extension
    char *extension = strrchr(encInfo->secret_fname, '.');
    if(extension == NULL)
    {
        return e_failure;
    }
    strcpy(encInfo->extn_secret_file, extension);
   }
  else
  {
    printf("Secret file is incorrect\n");
    return e_failure;
  }
    if(strstr(argv[4],".bmp")!=NULL)
    {
        printf("Stego file is Valid!\n");
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
 //call all encoding function inside this function
  // Step 1: Open all files
  if(open_files(encInfo)==e_success)
  {
   printf("File opened succesfully\n");
  }
  else
  {
  printf("Unable to open file\n");
  return e_failure;
  }
  
  // Step 2: Check image capacity
  if(check_capacity(encInfo)==e_success)
  {
    printf("Capacity checks successfully\n");
  }
  else
  {
    printf("Insufficient capacity\n");
    return e_failure;
  }
  // Rewind source image to beginning
  rewind(encInfo->fptr_src_image);

   // Step 3: Copy BMP header
  if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
  {
    printf("bmp header copied successfully\n");
  }
  else
  {
  printf("Header copying failed\n");
  return e_failure;
  }

  // Step 4: Encode magic string
   if (encode_magic_string(MAGIC_STRING, encInfo) != e_success)
  {
    printf("Magic string encoding failed\n");
    return e_failure;
  }
  printf("Magic string encoded successfully\n");

     // Step 5: Encode secret file extension
  if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) != e_success)
  {
    printf("Extension encoding failed\n");
    return e_failure;
  }
    printf("Extension encoded successfully\n");
   // printf("Extension before encoding: %s\n", encInfo->extn_secret_file);
   //step 6 : Encode secret file size
  if (encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
  {
    printf("File size encoding failed\n");
    return e_failure;
  }
  printf("File size encoded successfully\n");

  //step 7 : Encode secret file data
if (encode_secret_file_data(encInfo) != e_success)
{
    printf("Secret file data encoding failed\n");
    return e_failure;
}
printf("Secret file data encoded successfully\n");

//step 8 : Copy remaining image data
if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
{
    printf("Remaining image copying failed\n");
    return e_failure;
}
printf("Remaining image data copied successfully\n");

printf(BOLD GREEN "\n-> ENCODING SUCCESSFULL <-\n" RESET);
fclose(encInfo->fptr_src_image);
fclose(encInfo->fptr_secret);
fclose(encInfo->fptr_stego_image);
return e_success;
}

// opening 3 files 
 Status open_files(EncodeInfo *encInfo)
   {
    // beautiful.bmp in read mode
  //FILE *fptr=fopen(file name," r");
  //if(fptr==null)

  encInfo->fptr_src_image=fopen(encInfo->src_image_fname,"rb");
    if(encInfo->fptr_src_image ==NULL)
    {
    perror("fopen");
    fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);
    return e_failure;
    }

  // secret.txt open in read mode
  encInfo->fptr_secret=fopen(encInfo->secret_fname,"rb");
    if(encInfo->fptr_secret ==NULL)
  {
        	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
    return e_failure;
   }

  // stego.bmp open in write mode
  encInfo->fptr_stego_image=fopen(encInfo->stego_image_fname,"wb");
    if(encInfo->fptr_stego_image==NULL)
    {
         	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);
      return e_failure;
    }
    //no failure so return e_success
     return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
  //beautiful.bmp capacity
    encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);
    //secret.txt capacity
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);

    //if(encInfo->image_capacity>=(8*(2+4+4+encInfo->size_secret_file)))
     // 2-> magic string "#*" 4-> secret file extension 4-> secret file size 
      int size_of_info = strlen(MAGIC_STRING)+sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(int) + encInfo->size_secret_file;
      
    if(encInfo->image_capacity >= (size_of_info * 8))
    {
        return e_success;
    }
    else
    return e_failure;
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{ 
    char arr[54];
    //read the source image
    if(fread(arr, 1, 54, fptr_src_image)!=54)
    {
    return e_failure;
    }
  // copy to the destination image
    if(fwrite(arr, 1, 54, fptr_dest_image)!=54)
    {
      return e_failure;
    }
    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    if (encode_data_to_image((char *)magic_string,strlen(magic_string), encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
    {
        return e_success;
    }
    return e_failure;
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image,FILE *fptr_stego_image)
{
    char arr[8];
    for (int i = 0; i < size; i++)
    {
        // Read 8 bytes from source image
        if (fread(arr, 1, 8, fptr_src_image) != 8)
        {
            return e_failure;
        }
        // Encode one character into 8 image bytes
        encode_byte_to_lsb(data[i], arr);

        // Write modified bytes into destination image
        if (fwrite(arr, 1, 8, fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }
    return e_success;
}

/* Encode secret file extension */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    if (encode_data_to_image((char *)file_extn, strlen(file_extn),encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
    {
        return e_success;
    }
    return e_failure;
}


Status encode_byte_to_lsb(char data, char *arr)
{
    for(int i = 0 ; i < 8; i++)
    { //extract one bit from data-> lsb 
        char get = (data>>i) & 1;
     //clear the last bit of the image byte
        arr[i] = arr[i] & (~1);
     //both combine/add image byte & data lsb
        arr[i] = arr[i] | get;
    }
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{   //We receive the secret file size through file_size.
    int size = (int)file_size;

    if (encode_data_to_image((char *)&size,sizeof(int),encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        return e_success;
    }
    return e_failure;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    rewind(encInfo->fptr_secret);
    for (int i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(&ch, 1, 1, encInfo->fptr_secret);

        if (encode_data_to_image(&ch, 1,encInfo->fptr_src_image,encInfo->fptr_stego_image) != e_success)
        {
            return e_failure;
        }
    }
    return e_success;
}
// Original image:  beautiful.bmp
// First 100 bytes  → Used for secret data
// Remaining bytes  → Must be copied normally
// Output image: stego.bmp
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        // Copy the remaining byte into destination image
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
        {
            return e_failure;
        }
    }
    return e_success;
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width,height;
    //Read width from 18 to 21 
    fseek(fptr_image,18,SEEK_SET);

    fread(&width,sizeof(uint),1,fptr_image);

    //Read height from 22 to 25
    fseek(fptr_image,22,SEEK_SET);

    fread(&height,sizeof(uint),1,fptr_image);
    return width*height*3;
}

//secret file size
uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);
    long size=ftell(fptr);
    rewind(fptr);
    return (uint)size;
}

