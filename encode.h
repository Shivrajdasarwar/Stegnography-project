/* Name: Shivraj Dasarwar
   Date: 30/07/2025
   Project: Stegnography project
*/

#ifndef ENCODE_H
#define ENCODE_H

#include "types.h" // Contains user-defined types like Status, OperationType

// ========================= CONSTANT DEFINITIONS =========================
#define MAX_SECRET_BUF_SIZE 1         // Maximum bytes read from secret file at a time
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8) // Bytes required in image to store 1 byte of secret
#define MAX_FILE_SUFFIX 5              // Maximum length of secret file extension (e.g., ".txt")

// ========================= STRUCTURE DEFINITIONS =========================
typedef struct _EncodeInfo
{
    /* Source Image Info */
    char *src_image_fname;     // Name of source BMP image
    FILE *fptr_src_image;      // File pointer to source BMP image
    uint image_capacity;       // Capacity of image in bytes (calculated)
    // uint bits_per_pixel;     // (Optional) Bits per pixel, not used currently
    // char image_data[MAX_IMAGE_BUF_SIZE]; // (Optional) Buffer for image data

    /* Secret File Info */
    char *secret_fname;        // Name of the secret file to hide
    FILE *fptr_secret;         // File pointer to secret file
    char extn_secret_file[MAX_FILE_SUFFIX]; // Secret file extension
    // char secret_data[MAX_SECRET_BUF_SIZE]; // (Optional) Buffer for secret file data
    long size_secret_file;     // Size of secret file in bytes

    /* Stego Image Info */
    char *stego_image_fname;   // Name of output stego BMP image
    FILE *fptr_stego_image;    // File pointer to stego BMP image

} EncodeInfo;

// ========================= FUNCTION PROTOTYPES =========================

// Validate if the secret message can fit into image capacity
Status validate_secret_message(const char *message, unsigned int image_capacity);

// Determine whether the operation is encoding or decoding
OperationType check_operation_type(char *argv[]);

// Read and validate encoding arguments from command-line arguments
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo);

// Perform the encoding process
Status do_encoding(EncodeInfo *encInfo);

// Open source, secret, and destination files
Status open_files(EncodeInfo *encInfo);

// Check if source image can store the secret file
Status check_capacity(EncodeInfo *encInfo);

// Get total pixel data size from BMP image
uint get_image_size_for_bmp(FILE *fptr_image);

// Get file size in bytes
uint get_file_size(FILE *fptr);

// Copy BMP header from source to destination
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

// Encode magic string into image
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo);

// Encode size of secret file extension
Status encode_secret_file_extn_size(int file_size, EncodeInfo *encInfo);

// Encode secret file extension into image
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo);

// Encode size of secret file
Status encode_secret_file_size(int file_size, EncodeInfo *encInfo);

// Encode the actual secret file data
Status encode_secret_file_data(EncodeInfo *encInfo);

// Encode a block of data into image pixels
Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image);

// Encode a single byte into the Least Significant Bit (LSB) of image data
Status encode_byte_to_lsb(char data, char *image_buffer);

// Encode an integer into the Least Significant Bits of image data
Status encode_int_to_lsb(int data, char *image_buffer);

// Copy remaining image bytes after encoding secret data
Status copy_remaining_img_data(EncodeInfo *encInfo);

// Close all opened encoding files
void close_encode_files(EncodeInfo *encInfo);

#endif
