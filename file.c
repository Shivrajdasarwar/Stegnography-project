/* Name: Shivraj Dasarwar
   Date: 30/07/2025
   Project: Stegnography project
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "encode.h"
#include "types.h"

// ============================================================================
// 📏 Get total pixel data size from BMP file
// ============================================================================
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    // Seek to byte offset 18 to read width & height
    if (fseek(fptr_image, 18, SEEK_SET) != 0)
    {
        perror("Error seeking to width and height in BMP header");
        return 0;
    }

    // Read width & height (4 bytes each, little endian)
    if (fread(&width, sizeof(uint), 1, fptr_image) != 1 ||
        fread(&height, sizeof(uint), 1, fptr_image) != 1)
    {
        perror("Error reading width and height from BMP header");
        return 0;
    }

    // Return total size in bytes (3 bytes per pixel - RGB)
    return width * height * 3;
}

// ============================================================================
// 📂 Open all required files for encoding
// ============================================================================
Status open_files(EncodeInfo *encInfo)
{
    printf("\n📂 ====================== OPENING REQUIRED FILES ====================== 📂\n");

    // Open source image file (read mode)
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    if (encInfo->fptr_src_image == NULL)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        perror("fopen");
        fprintf(stderr, "Error: Unable to open source image file: %s\n", encInfo->src_image_fname);
        return e_failure;
    }
    printf("✅ Opened source image file : %s\n", encInfo->src_image_fname);

    // Open secret file (read mode)
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    if (encInfo->fptr_secret == NULL)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        perror("fopen");
        fprintf(stderr, "Error: Unable to open secret file: %s\n", encInfo->secret_fname);
        return e_failure;
    }
    printf("✅ Opened secret file: %s\n", encInfo->secret_fname);

    // Open stego image file (write mode)
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    if (encInfo->fptr_stego_image == NULL)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        perror("fopen");
        fprintf(stderr, "Error: Unable to open stego image file: %s\n", encInfo->stego_image_fname);
        return e_failure;
    }
    printf("✅ Opened stego image file for writing : %s\n", encInfo->stego_image_fname);

    return e_success; // All files opened successfully
}

// ============================================================================
// 🔒 Close all opened files for encoding
// ============================================================================
void close_encode_files(EncodeInfo *encInfo)
{
    printf("\n🔒 ===================== CLOSING OPENED FILES ===================== 🔒\n");
    int any_file_closed = 0;

    // Close source image file
    if (encInfo->fptr_src_image != NULL)
    {
        if (fclose(encInfo->fptr_src_image) == 0)
        {
            printf("✅ Closed source image file : %s\n", encInfo->src_image_fname);
            encInfo->fptr_src_image = NULL;
            any_file_closed = 1;
        }
        else
        {
            printf("⚠️ Failed to close source image file : %s\n", encInfo->src_image_fname);
        }
    }

    // Close secret file
    if (encInfo->fptr_secret != NULL)
    {
        if (fclose(encInfo->fptr_secret) == 0)
        {
            printf("✅ Closed secret file : %s\n", encInfo->secret_fname);
            encInfo->fptr_secret = NULL;
            any_file_closed = 1;
        }
        else
        {
            printf("⚠️ Failed to close secret file : %s\n", encInfo->secret_fname);
        }
    }

    // Close stego image file
    if (encInfo->fptr_stego_image != NULL)
    {
        if (fclose(encInfo->fptr_stego_image) == 0)
        {
            printf("✅ Closed output image file : %s\n", encInfo->stego_image_fname);
            encInfo->fptr_stego_image = NULL;
            any_file_closed = 1;
        }
        else
        {
            printf("⚠️ Failed to close output image file : %s\n", encInfo->stego_image_fname);
        }
    }

    // Final status
    if (any_file_closed)
    {
        printf("\n📌 All files closed successfully!\n");
    }
    else
    {
        printf("\n⚠️ No files were closed.\n");
    }
}
