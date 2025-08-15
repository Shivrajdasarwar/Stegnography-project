/* Name: Shivraj Dasarwar
   Date: 30/07/2025
   Project: Stegnography project
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "encode.h"
#include "types.h"
#include "common.h"

// Check whether the operation type is encode, decode, or unsupported
OperationType check_operation_type(char *argv[])
{
    if (argv[1] == NULL)
    {
        return e_unsupported;
    }

    if (strcmp(argv[1], "-e") == 0) // Encoding
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0) // Decoding
    {
        return e_decode;
    }
    else // Anything else is unsupported
    {
        return e_unsupported;
    }
}

// Read and validate encoding arguments from the command line
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // Initialize all file pointers to NULL to prevent undefined behavior
    encInfo->fptr_src_image = NULL;
    encInfo->fptr_secret = NULL;
    encInfo->fptr_stego_image = NULL;

    printf("\n🛠 ================== VALIDATING ENCODE ARGUMENTS ================== 🛠\n");

    // Validate source image file (.bmp)
    char *bmp = strstr(argv[2], ".bmp");
    if (bmp != NULL && strcmp(bmp, ".bmp") == 0)
    {
        encInfo->src_image_fname = argv[2];
        printf("✅ Source image validated: %s\n", argv[2]);
    }
    else
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("Invalid source image file. File must be <.bmp image>\n");
        return e_failure;
    }

    // Extract file extension from the secret file
    char *ext = strrchr(argv[3], '.');

    if (ext != NULL)
    {
        if (strcmp(ext, ".c") == 0 || strcmp(ext, ".sh") == 0 || strcmp(ext, ".txt") == 0)
        {
            encInfo->secret_fname = argv[3];
            strcpy(encInfo->extn_secret_file, ext);
            printf("✅ Secret file validated: %s\n", argv[3]);
        }
        else
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            printf("Invalid secret file extension\n");
            printf("Allowed: .txt, .c, .sh\n");
            return e_failure;
        }
    }
    else
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("Secret file has no extension\n");
        printf("Allowed: .txt, .c, .sh\n");
        return e_failure;
    }

    // Validate or set default output stego image file
    if (argv[4] == NULL)
    {
        printf("⚠️ Output file not mentioned. Creating 'stego.bmp' as default...\n");
        encInfo->stego_image_fname = "stego.bmp";
    }
    else
    {
        char *bmp_ext = strstr(argv[4], ".bmp");
        if (bmp_ext != NULL && strcmp(bmp_ext, ".bmp") == 0)
        {
            encInfo->stego_image_fname = argv[4];
            printf("✅ Output image validated: %s\n", argv[4]);
        }
        else
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            printf("Invalid output image file. File must be <output_file_name.bmp>\n");
            return e_failure;
        }
    }

    printf("🎯 All encode arguments validated successfully!\n");
    printf("====================================================================\n\n");
    return e_success;
}

// Check if source image has enough capacity to store secret data
Status check_capacity(EncodeInfo *encInfo)
{
    printf("\n📏 Checking capacity of %s to hold %s...\n", encInfo->src_image_fname, encInfo->secret_fname);

    // Get total capacity of the image in bytes
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    // Calculate required size for encoding (in bits, then bytes)
    int encoding_size = 54 + (((strlen(MAGIC_STRING)) + 4 + (strlen(encInfo->extn_secret_file)) + 4 + get_file_size(encInfo->fptr_secret)) * 8);

    if (encInfo->image_capacity >= encoding_size)
    {
        printf("✅ Image has enough capacity.\n");
        return e_success;
    }
    printf("\n🚫 Image does not have enough capacity to encode secret file.\n");
    return e_failure;
}

// Get file size in bytes
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END); // Move pointer to end
    return ftell(fptr);       // Return the position (size in bytes)
}

// Copy BMP header (54 bytes) from source image to destination stego image
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    printf("\n📄 Copying BMP Header from source to destination...\n");

    // Ensure reading from start of the source image
    rewind(fptr_src_image);

    char str[54]; // BMP header is always 54 bytes

    // Read BMP header
    if (fread(str, 54, 1, fptr_src_image) != 1)
    {
        perror("Error: reading BMP header");
        return e_failure;
    }

    // Write BMP header to stego image
    if (fwrite(str, 54, 1, fptr_dest_image) != 1)
    {
        perror("Error: writing BMP header");
        return e_failure;
    }

    printf("✅ BMP Header copied successfully.\n");
    return e_success;
}

// Encode the magic string into the image
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    printf("\n🔐 Encoding Magic String into image...\n");

    if (encode_data_to_image(magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("Failed to encode magic string into the image.\n");
        return e_failure;
    }

    printf("✅ Magic String encoded successfully.\n");
    return e_success;
}

// Encode the size of the secret file's extension
Status encode_secret_file_extn_size(int file_size, EncodeInfo *encInfo)
{
    char buffer[32];

    printf("\n📦 Encoding secret file extension size into image...\n");

    // Read 32 bytes from the source image
    if (fread(buffer, 32, 1, encInfo->fptr_src_image) != 1)
    {
        perror("Error: reading from source image during file size encoding");
        return e_failure;
    }

    // Encode the file size into the buffer (LSB method)
    if (encode_int_to_lsb(file_size, buffer) != e_success)
    {
        fprintf(stderr, "Failed to encode file size into image buffer\n");
        return e_failure;
    }

    // Write 32 bytes to the stego image
    if (fwrite(buffer, 32, 1, encInfo->fptr_stego_image) != 1)
    {
        perror("Error writing encoded file size to stego image");
        return e_failure;
    }

    printf("✅ Secret file extension size encoded successfully.\n");
    return e_success;
}

// Encode the actual file extension (e.g., ".txt")
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    printf("\n📝 Encoding secret file extension into image...\n");

    // Encode the file extension string into the image
    if (encode_data_to_image(file_extn, strlen(file_extn), encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
        return e_failure;

    printf("✅ Secret file extension encoded successfully.\n");
    return e_success;
}
Status encode_secret_file_size(int file_size, EncodeInfo *encInfo)
{
    printf("\n📏 =================== Encoding Secret File Size =================== 📏\n");
    printf("Encoding secret file size into image...\n");

    encInfo->size_secret_file = file_size; // Store secret file size in struct
    char buffer[32]; // Buffer to hold 32 bytes for encoding file size bits

    // Read 32 bytes from the source image
    if (fread(buffer, 32, 1, encInfo->fptr_src_image) != 1)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        perror("Error: reading from source image while encoding secret file size");
        return e_failure;
    }

    // Encode the 32-bit file size into LSBs
    if (encode_int_to_lsb(file_size, buffer) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Failed to encode secret file size into image buffer\n");
        return e_failure;
    }

    // Write 32 bytes to the stego image
    if (fwrite(buffer, 32, 1, encInfo->fptr_stego_image) != 1)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        perror("Error: writing encoded secret file size to stego image");
        return e_failure;
    }

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    printf("\n📂 ================== Encoding Secret File Data ==================== 📂\n");

    // Move file pointer to start of secret file
    if (fseek(encInfo->fptr_secret, 0, SEEK_SET) != 0)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        perror("Error: fseek failed on secret file");
        return e_failure;
    }

    // Allocate buffer for the secret file contents
    char *buffer = (char *)malloc(encInfo->size_secret_file);
    if (!buffer)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("Error: Memory allocation failed for secret file buffer\n");
        return e_failure;
    }

    // Read the secret file into buffer
    if (fread(buffer, encInfo->size_secret_file, 1, encInfo->fptr_secret) != 1)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        perror("Error reading from secret file");
        free(buffer);
        return e_failure;
    }

    // Null-terminate for safety (though not strictly required for binary data)
    buffer[encInfo->size_secret_file] = '\0';

    // Encode the secret file data into image
    if (encode_data_to_image(buffer, encInfo->size_secret_file, encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("Error: Failed to encode secret file data into image\n");
        free(buffer);
        return e_failure;
    }

    free(buffer); // Free allocated memory
    return e_success;
}

Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[8]; // Buffer to store 8 bytes from image

    // Loop through each byte of data to encode
    for (int i = 0; i < size; i++)
    {
        // Read 8 bytes from the source image
        if (fread(buffer, 8, 1, fptr_src_image) != 1)
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            perror("Error: Failed to read 8 bytes from source image");
            return e_failure;
        }

        // Encode one byte of data into those 8 bytes
        if (encode_byte_to_lsb(data[i], buffer) != e_success)
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            fprintf(stderr, "Error: Failed to encode byte %d (char: '%c') to LSB\n", i, data[i]);
            return e_failure;
        }

        // Write modified 8 bytes to stego image
        if (fwrite(buffer, 8, 1, fptr_stego_image) != 1)
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            perror("Error: Failed to write encoded bytes to stego image");
            return e_failure;
        }
    }

    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    // Loop over 8 bits of the data byte
    for (int i = 0; i < 8; i++)
    {
        // Set LSB of image_buffer[i] to bit value of data
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> (7 - i)) & 1);
    }
    return e_success;
}

Status encode_int_to_lsb(int data, char *image_buffer)
{
    // Loop over 32 bits of the integer
    for (int i = 0; i < 32; i++)
    {
        // Set LSB of image_buffer[i] to corresponding bit of data
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> (31 - i)) & 1);
    }
    return e_success;
}

Status copy_remaining_img_data(EncodeInfo *encInfo)
{
    printf("\n🖼️ =============== Copying Remaining Image Data ================= 🖼️\n");

    char ch; // Single byte buffer

    // Copy any remaining bytes after encoding is done
    while (fread(&ch, 1, 1, encInfo->fptr_src_image) == 1)
    {
        if (fwrite(&ch, 1, 1, encInfo->fptr_stego_image) != 1)
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            perror("Error: Failed to write remaining byte to stego image");
            return e_failure;
        }
    }

    // Check for read errors
    if (ferror(encInfo->fptr_src_image))
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        perror("Error: Failed to read remaining data from source image");
        return e_failure;
    }

    return e_success;
}
