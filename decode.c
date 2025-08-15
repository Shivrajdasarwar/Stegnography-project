/* Name: Shivraj Dasarwar
   Date: 30/07/2025
   Project: Stegnography project
*/

#include <stdio.h>
#include "decode.h"
#include "types.h"
#include <string.h>
#include "common.h"

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo)
{
    printf("\n🔓 ======================== DECODING OPERATION STARTED ======================== 🔓\n\n"); // Decorative start banner

    // Open stego image file
    if (open_image_file(decInfo) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n"); // Decorative error banner
        fprintf(stderr, "Error: Failed to open stego image file\n");
        return e_failure;
    }
    printf("✅ Image file opened successfully\n"); // Success message with emoji

    // Decode magic string
    if (decode_magic_string(MAGIC_STRING, decInfo) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n"); 
        fprintf(stderr, "Error: Magic string decoding failed\n");
        return e_failure;
    }
    printf("✅ Magic string decoded successfully\n");

    // Decode secret file extension size
    if (decode_secret_file_extn_size(&(decInfo->size_secret_file_extn), decInfo) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to decode secret file extension size\n");
        return e_failure;
    }
    printf("✅ Secret file extension size decoded successfully\n");

    // Decode secret file extension
    if (decode_secret_file_extn(decInfo) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to decode secret file extension\n");
        return e_failure;
    }
    printf("✅ Secret file extension decoded successfully\n");

    // Decode secret file size
    if (decode_secret_file_size(decInfo) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to decode secret file size\n");
        return e_failure;
    }
    printf("✅ Secret file size decoded successfully\n");

    // Decode secret file data
    if (decode_secret_file_data(decInfo) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to decode secret file data\n");
        return e_failure;
    }
    printf("✅ Secret file data decoded successfully\n");

    return e_success; // Final success return
}
