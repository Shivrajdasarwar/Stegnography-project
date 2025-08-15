/* Name: Shivraj Dasarwar
   Date: 30/07/2025
   Project: Stegnography project
*/

#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include <ctype.h>
#include "types.h" 

// ============================ CONSTANTS ============================ //
#define MAX_SECRET_BUF_SIZE 1                           // Buffer size for secret data
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)    // Buffer size for image data (8 bits per byte)
#define MAX_FILE_SUFFIX1 5                              // Max length for file extensions (e.g. ".txt")

// ============================ STRUCTURES ============================ //
typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;       // File name of stego image
    FILE *fptr_stego_image;        // File pointer for stego image

    /* Secret File Info */
    char *secret_fname;            // File name of secret file
    FILE *fptr_secret;             // File pointer for secret file

    /* Decoding metadata */
    int decode_size_secret_file;   // Size of decoded secret file
    int size_secret_file_extn;     // Size of file extension
    char extn_secret_file[MAX_FILE_SUFFIX1]; // Stores ".txt", ".c", etc.
    char magic_string[3];          // 2 chars + null terminator for magic string
} DecodeInfo;

// ============================ FUNCTION PROTOTYPES ============================ //

// Check operation type
OperationType check_operation_type(char *argv[]);

// Read and validate decode args from argv
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

// Perform the decoding
Status do_decoding(DecodeInfo *decInfo);

// Get file pointers for input/output files
Status open_image_file(DecodeInfo *decInfo);

// Decode and verify magic string
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);

// Decode the secret file extension size
Status decode_secret_file_extn_size(int *file_size, DecodeInfo *decInfo);

// Decode the secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo);

// Decode secret file size
Status decode_secret_file_size(DecodeInfo *decInfo);

// Decode secret file data
Status decode_secret_file_data(DecodeInfo *decInfo);

// Core decoding function (extracts data from image)
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image, DecodeInfo *decInfo);

// Decode a single byte from 8 LSBs of image buffer
Status decode_lsb_to_byte(char *data, char *image_buffer);

// Decode an integer value from LSBs
Status decode_int_to_lsb(int *data, char *buffer);

// Display output message after decoding
Status display_decoded_message(DecodeInfo *decInfo);

// Close all opened decode files
void close_decode_files(DecodeInfo *decInfo);

#endif
