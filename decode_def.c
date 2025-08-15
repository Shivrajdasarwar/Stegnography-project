/* Name: Shivraj Dasarwar
   Date: 30/07/2025
   Project: Stegnography project
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "decode.h"
#include "encode.h"
#include "types.h"
#include "common.h"

// open image file
Status open_image_file(DecodeInfo *decInfo)
{
    printf("\n📂 ============================ FILE OPENING ============================= 📂\n");
    printf("File Opening required\n");
    // Try to open the stego image file in read mode
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");

    // Check if the file was opened successfully
    if (decInfo->fptr_stego_image == NULL)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        perror("fopen");
        fprintf(stderr, "Error: Failed to open the image file: %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    else
    {
        printf("✅ Opened image file : %s\n", decInfo->stego_image_fname);
    }

    return e_success;
}

// Closing files
void close_decode_files(DecodeInfo *decInfo)
{
    printf("\n📦 ============================ CLOSING FILES ============================= 📦\n");
    printf("Closing all opened files\n");
    int any_file_closed = 0;

    // Close stego image file
    if (decInfo->fptr_stego_image != NULL)
    {
        if (fclose(decInfo->fptr_stego_image) == 0)
        {
            printf("✅ Closed image file: %s\n", decInfo->stego_image_fname);
            decInfo->fptr_stego_image = NULL;
            any_file_closed = 1;
        }
        else
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            printf("Failed to close image file : %s\n", decInfo->stego_image_fname);
        }
    }

    // Close secret output file
    if (decInfo->fptr_secret != NULL)
    {
        if (fclose(decInfo->fptr_secret) == 0)
        {
            printf("✅ Closed secret output file : %s\n", decInfo->secret_fname);
            decInfo->fptr_secret = NULL;
            any_file_closed = 1;
        }
        else
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            printf("Failed to close secret output file: %s\n", decInfo->secret_fname);
        }
    }

    if (any_file_closed)
    {
        printf("📢 Opened Files closed successfully\n");
    }
    else
    {
        printf("ℹ️ No decode files were open to close\n");
    }
}

// Function to read and validate decode arguments from argv
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    printf("\n🔍 ============================ VALIDATION ============================= 🔍\n");

    // Initialize all file pointers to NULL to prevent undefined behavior
    decInfo->fptr_stego_image = NULL;
    decInfo->fptr_secret = NULL;

    printf("Validating decoding arguments...\n");

    // Validate stego image file extension
    char *bmp_ext = strstr(argv[2], ".bmp");
    if (bmp_ext != NULL && strcmp(bmp_ext, ".bmp") == 0)
    {
        decInfo->stego_image_fname = argv[2];
        printf("✅ Source image validated: %s\n", argv[2]);
    }
    else
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Invalid stego image file. Expected a .bmp file\n");
        return e_failure;
    }

    // Handle optional output filename
    if (argv[3] == NULL)
    {
        // User did not provide output filename, use default
        decInfo->secret_fname = "decode_secret";
    }
    else
    {
        char *ext = strrchr(argv[3], '.');

        if (ext != NULL)
        {
            // Extension found – reject it
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            if (strcmp(ext, ".c") == 0 || strcmp(ext, ".sh") == 0 || strcmp(ext, ".txt") == 0)
            {
                printf("Error: Do not include file extension in output filename\n");
                printf("Just enter a file name without extension <output_file_name>\n");
                return e_failure;
            }
            else
            {
                printf("Error: Unknown extension provided. Please avoid using extensions\n");
                return e_failure;
            }
        }

        // No extension, valid filename
        decInfo->secret_fname = argv[3];
    }

    printf("✅ All decode arguments validated successfully!\n");
    return e_success;
}

/* Decode and validate the magic string embedded in the image */
Status decode_magic_string(char *expected_magic_string, DecodeInfo *decInfo)
{
    printf("\n✨ ============================ DECODING MAGIC STRING ============================= ✨\n");

    // Move the file pointer to the start of pixel data (usually at byte 54 in BMP)
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    int magic_len = strlen(expected_magic_string);
    char decoded_magic[magic_len + 1];

    // Decode 'magic_len' characters
    if (decode_data_from_image(decoded_magic, magic_len, decInfo->fptr_stego_image, decInfo) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Failed to decode magic string data from image\n");
        return e_failure;
    }

    decoded_magic[magic_len] = '\0';

    if (strcmp(expected_magic_string, decoded_magic) != 0)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "Error: Magic string not matching. Expected \"%s\", found \"%s\"\n", expected_magic_string, decoded_magic);
        return e_failure;
    }

    printf("✅ Magic string decoded successfully!\n");
    return e_success;
}

/* Decode the secret file extension size */
Status decode_secret_file_extn_size(int *file_size, DecodeInfo *decInfo)
{
    printf("\n📏 ============================ DECODING FILE EXTENSION SIZE ============================= 📏\n");

    char buffer[32];

    if (fread(buffer, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("Error: Unable to read from source image while decoding file size\n");
        return e_failure;
    }

    if (decode_int_to_lsb(file_size, buffer) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("Error: Failed to decode file size from image buffer\n");
        return e_failure;
    }

    printf("✅ File extension size decoded successfully!\n");
    return e_success;
}

/* Decode the secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    printf("\n📂 ===================== Decoding Secret File Extension ===================== 📂\n");

    // Allocate a buffer with space for null terminator
    char extn[decInfo->size_secret_file_extn + 1];

    // Decode the file extension
    if (decode_data_from_image(extn, decInfo->size_secret_file_extn, decInfo->fptr_stego_image, decInfo) != e_success)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        return e_failure;
    }

    extn[decInfo->size_secret_file_extn] = '\0'; // Null-terminate the decoded extension

    strcpy(decInfo->extn_secret_file, extn); // Store it in DecodeInfo

    int f = 1;
    if (strcmp(decInfo->secret_fname, "decode_secret") == 0)
    {
        f = 0;
        printf("\n⚠️ Output file not mentioned. Creating decode_secret%s as default...\n", extn);
    }

    // Construct final secret file name with extension
    char output_filename[100];
    snprintf(output_filename, sizeof(output_filename), "%s%s", decInfo->secret_fname, extn);
    decInfo->secret_fname = strdup(output_filename); // Dynamically allocate the final filename

    if (f)
    {
        printf("\n✅ Output file mentioned. Created your %s file\n", decInfo->secret_fname);
    }

    printf("\n✅ ======================== Extension Decoded ======================== ✅\n");
    return e_success;
}

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    printf("\n📂 ====================== Decoding Secret File Size ====================== 📂\n");

    char buffer[32];

    if (fread(buffer, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        return e_failure;
    }

    if (decode_int_to_lsb(&(decInfo->decode_size_secret_file), buffer) != e_success)
    {
        printf("\n🚫 Failed to decode file size from image buffer\n");
        return e_failure;
    }

    printf("\n✅ ======================== Size Decoded Successfully ======================== ✅\n");
    return e_success;
}

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    printf("\n📂 ====================== Decoding Secret File Data ====================== 📂\n");

    char *data = (char *)malloc(decInfo->decode_size_secret_file + 1);
    if (data == NULL)
    {
        printf("\n🚫 Memory allocation failed\n");
        return e_failure;
    }

    if (decode_data_from_image(data, decInfo->decode_size_secret_file, decInfo->fptr_stego_image, decInfo) != e_success)
    {
        free(data);
        printf("\n🚫 Error while decoding file data\n");
        return e_failure;
    }

    printf("\n📄 Opening output %s file\n", decInfo->secret_fname);
    decInfo->fptr_secret = fopen(decInfo->secret_fname, "w+");
    if (decInfo->fptr_secret == NULL)
    {
        printf("\n🚫 Failed to open secret output file for writing : %s\n", decInfo->secret_fname);
        free(data);
        return e_failure;
    }
    else
    {
        printf("\n✅ Opened secret output file for writing : %s\n", decInfo->secret_fname);
    }

    printf("\n✏️ Writing decoded data to output file: %s\n", decInfo->secret_fname);
    fprintf(decInfo->fptr_secret, "%s", data);

    free(data);

    printf("\n✅ ====================== Data Written Successfully ====================== ✅\n");
    return e_success;
}

/* Decode data from stego image to buffer */
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image, DecodeInfo *decInfo)
{
    char buffer[8];

    for (int i = 0; i < size; i++)
    {
        if (fread(buffer, 8, 1, fptr_stego_image) != 1)
        {
            printf("\n🚫 Failed to read from stego image\n");
            return e_failure;
        }

        if (decode_lsb_to_byte(&data[i], buffer) != e_success)
        {
            printf("\n🚫 Failed to decode byte\n");
            return e_failure;
        }
    }

    return e_success;
}

/* Decode a byte from the LSBs of 8 image bytes */
Status decode_lsb_to_byte(char *data, char *image_buffer)
{
    char ch = 0;
    int i;

    for (i = 0; i < 8; i++)
    {
        ch = ch << 1 | (image_buffer[i] & 1);
    }

    *data = ch;

    return e_success;
}

/*Decode secret file extension size*/
Status decode_int_to_lsb(int *data, char *buffer)
{
    int value = 0;
    int i;

    for (i = 0; i < 32; i++)
    {
        value = value << 1;
        value |= (buffer[i] & 1);
    }

    *data = value;

    return e_success;
}

Status display_decoded_message(DecodeInfo *decInfo)
{
    char choice, ch;

    printf("\n📢 Do you want to view the decoded message?\n");

    while (1)
    {
        printf("Press (y/n): ");
        if (scanf(" %c", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("\n🚫 Invalid input. Please enter 'y' or 'n'.\n");
            continue;
        }

        choice = tolower(choice);

        if (choice == 'y')
        {
            decInfo->fptr_secret = fopen(decInfo->secret_fname, "r");
            rewind(decInfo->fptr_secret);

            printf("\n📜 ==================== Decoded Message ==================== 📜\n");
            while (fread(&ch, 1, 1, decInfo->fptr_secret) == 1)
            {
                putchar(ch);
            }
            printf("\n📜 ========================================================== 📜\n");

            fclose(decInfo->fptr_secret);
            printf("\n✅ Closed secret file : %s\n", decInfo->secret_fname);
            return e_success;
        }
        else if (choice == 'n')
        {
            printf("\nℹ️ Message not displayed as per your choice\n");
            return e_success;
        }
        else
        {
            printf("\n🚫 Invalid option. Please enter 'y' or 'n'.\n");
            while (getchar() != '\n');
        }
    }

    return e_failure;
}
