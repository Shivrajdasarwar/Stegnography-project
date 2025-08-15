/* Name: Shivraj Dasarwar
   Date: 30/07/2025
   Project: Stegnography project
*/

#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

Status do_encoding(EncodeInfo *encInfo)
{
    // Display start banner
    printf("\n🚀 ======================= ENCODING OPERATION STARTED ======================= 🚀\n\n");

    // Step 1: Open source and destination files
    if (open_files(encInfo) != e_success)
    {
        fprintf(stderr, "\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to open files\n");
        fprintf(stderr, "🚫 ================================================================= 🚫\n\n");
        return e_failure;
    }
    printf("✅ Files opened successfully\n");

    // Step 2: Check if image has enough capacity for secret data
    if (check_capacity(encInfo) != e_success)
    {
        fprintf(stderr, "\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("Error: %s does not have enough capacity to store %s\n",
               encInfo->src_image_fname, encInfo->secret_fname);
        fprintf(stderr, "🚫 ================================================================= 🚫\n\n");
        return e_failure;
    }

    // Step 3: Copy BMP header from source to destination
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        fprintf(stderr, "\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to copy BMP header\n");
        fprintf(stderr, "🚫 ================================================================= 🚫\n\n");
        return e_failure;
    }
    printf("✅ BMP header copied successfully\n");

    // Step 4: Encode magic string into image
    if (encode_magic_string(MAGIC_STRING, encInfo) != e_success)
    {
        fprintf(stderr, "\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to encode magic string\n");
        fprintf(stderr, "🚫 ================================================================= 🚫\n\n");
        return e_failure;
    }
    printf("✅ Magic string encoded successfully\n");

    // Step 5: Encode secret file extension size
    if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) != e_success)
    {
        fprintf(stderr, "\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to encode secret file extension size\n");
        fprintf(stderr, "🚫 ================================================================= 🚫\n\n");
        return e_failure;
    }
    printf("✅ Secret file extension size encoded successfully\n");

    // Step 6: Encode secret file extension
    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) != e_success)
    {
        fprintf(stderr, "\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to encode secret file extension\n");
        fprintf(stderr, "🚫 ================================================================= 🚫\n\n");
        return e_failure;
    }
    printf("✅ Secret file extension encoded successfully\n");

    // Step 7: Encode secret file size
    if (encode_secret_file_size(get_file_size(encInfo->fptr_secret), encInfo) != e_success)
    {
        fprintf(stderr, "\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to encode secret file size\n");
        fprintf(stderr, "🚫 ================================================================= 🚫\n\n");
        return e_failure;
    }
    printf("✅ Secret file size encoded successfully\n");

    // Step 8: Encode secret file data
    if (encode_secret_file_data(encInfo) != e_success)
    {
        fprintf(stderr, "\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to encode secret file data\n");
        fprintf(stderr, "🚫 ================================================================= 🚫\n\n");
        return e_failure;
    }
    printf("✅ Secret file data encoded successfully\n");

    // Step 9: Copy remaining image data
    if (copy_remaining_img_data(encInfo) != e_success)
    {
        fprintf(stderr, "\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to copy remaining image data\n");
        fprintf(stderr, "🚫 ================================================================= 🚫\n\n");
        return e_failure;
    }
    printf("✅ Remaining image data copied successfully\n");

    // Display completion banner
    printf("\n🎯 ==================== ENCODING OPERATION COMPLETED ==================== 🎯\n");

    return e_success;
}
