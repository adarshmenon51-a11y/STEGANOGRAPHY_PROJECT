/*
  Name: Adarsh Menon
  Batch: 26018F_369
  Description: Steganography

*/


#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[])   // ./a.out -e <source_file> <secret_data_file> [optional output]
{
    // Basic argument check
    if (argc < 2)
    {
        printf("Usage:\n");
        printf("Encoding: ./a.out -e <source_file.bmp> <secret_file> [output_file.bmp]\n");
        printf("Decoding: ./a.out -d <stego_file.bmp> [output_file]\n");
        return e_failure;
    }

    // step 1 -> check check_operation_type(argv[1]) is returning e_encode or not
    OperationType op = check_operation_type(argv[1]);

    if (op == e_encode)
    {
        // yes -> EncodeInfo encInfo;
        EncodeInfo encInfo;
        printf("Encoding...\n");
        // check read_and_validate_encode_args(argv, &encInfo) is returning e_success or e_failure
        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            // failure -> print error msg and stop
            printf("ERROR: Invalid encode arguments\n");
            printf("Usage: ./a.out -e <source_file.bmp> <secret_file> [output_file.bmp]\n");
            return e_failure;
        }

        // success -> print success msg
        printf("INFO: Arguments validated successfully\n");

        // check do_encoding(&encInfo) is returning e_success or e_failure
        if (do_encoding(&encInfo) == e_failure)
        {
            // failure -> print error msg and stop
            printf("ERROR: Encoding failed\n");
            return e_failure;
        }

        // success -> print success msg and stop
        printf("INFO: Encoding completed successfully\n");
    }
    else if (op == e_decode)
    {
        // TODO: implement decoding (DecodeInfo, read_and_validate_decode_args, do_decoding)
        printf("Decoding...\n");
        DecodeInfo decInfo;

        // check read_and_validate_decode_args(argv, &encInfo) is returning e_success or e_failure
        if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            // failure -> print error msg and stop
            printf("ERROR: Invalid decode arguments\n");
            return e_failure;
        }

        // success -> print success msg
        printf("INFO: Arguments validated successfully\n");

        // check do_decoding(&encInfo) is returning e_success or e_failure
        if (do_decoding(&decInfo) == e_failure)
        {
            // failure -> print error msg and stop
            printf("ERROR: Decoding failed\n");
            return e_failure;
        }

        // success -> print success msg and stop
        printf("INFO: Decoding completed successfully\n");
    }
    else
    {
        printf("ERROR: Unsupported operation '%s'. Use -e for encode or -d for decode\n", argv[1]);
        return e_failure;
    }

    return e_success;
}

OperationType check_operation_type(char *symbol)
{
    //step 1 -> check symbol is -e or not
    if (strcmp(symbol, "-e") == 0)
    {
        // yes -> return e_encode
        return e_encode;
    }

    // step 2 -> check symbol is -d or not
    if (strcmp(symbol, "-d") == 0)
    {
        // yes -> return e_decode
        return e_decode;
    }

    // return e_unsupported
    return e_unsupported;
}