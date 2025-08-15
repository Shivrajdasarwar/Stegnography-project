/* Name: Shivraj Dasarwar
   Date: 30/07/2025
   Project: Stegnography project
*/

#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
    EncodeInfo encodeInfo; // Structure to hold encoding-related information
    DecodeInfo decodeInfo; // Structure to hold decoding-related information

    // 📌 Check if minimum arguments are passed
    if (argc < 2)
    {
        printf("\n📢 ===================== USAGE INSTRUCTIONS ===================== 📢\n");
        fprintf(stderr, "   To encode : %s -e <input.bmp> <secret.txt|.c|.sh> [optional output.bmp]\n", argv[0]);
        fprintf(stderr, "   To decode : %s -d <stego_image.bmp> [optional output_file]\n", argv[0]);
        printf("==================================================================\n");
        return 0;
    }

    // Determine operation type (encode or decode)
    OperationType op_type = check_operation_type(argv);

    // ======================= ENCODING MODE =======================
    if (op_type == e_encode)
    {
        // Expected: ./lsb_steg -e <input.bmp> <secret.txt> [output.bmp]
        if (argc >= 4 && argc <= 5)
        {
            if (read_and_validate_encode_args(argv, &encodeInfo) == e_success)
            {
                if (do_encoding(&encodeInfo) == e_success)
                {
                    close_encode_files(&encodeInfo);
                    printf("\n✅ ============================================================ ✅\n");
                    printf("   Hidden data encoded successfully into the image!\n");
                    printf("================================================================\n");
                }
                else
                {
                    close_encode_files(&encodeInfo);
                    printf("\n🚫 ============================ ERROR ============================= 🚫\n");
                    fprintf(stderr, "   Failed to perform encoding\n");
                    printf("====================================================================\n");
                    return e_failure;
                }
            }
            else
            {
                printf("\n🚫 ============================ ERROR ============================= 🚫\n");
                fprintf(stderr, "   Validation of encoding arguments failed\n");
                printf("====================================================================\n");
            }
        }
        else
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            fprintf(stderr, "   Invalid number of arguments for encoding\n");
            printf("====================================================================\n");
            fprintf(stderr, "Usage: %s -e <input.bmp> <secret.txt|.c|.sh> [optional output.bmp]\n", argv[0]);
        }
    }
    // ======================= DECODING MODE =======================
    else if (op_type == e_decode)
    {
        // Expected: ./lsb_steg -d <stego_image.bmp> [output.txt]
        if (argc >= 3 && argc <= 4)
        {
            if (read_and_validate_decode_args(argv, &decodeInfo) == e_success)
            {
                if (do_decoding(&decodeInfo) == e_success)
                {
                    close_decode_files(&decodeInfo);
                    printf("\n✅ ============================================================ ✅\n");
                    printf("   Hidden data successfully extracted from the image!\n");
                    printf("================================================================\n");
                    printf("📜 Decoding completed - displaying message:\n");
                    printf("********************************************************\n");

                    // Display the decoded message
                    display_decoded_message(&decodeInfo);
                }
                else
                {
                    close_decode_files(&decodeInfo);
                    printf("\n🚫 ============================ ERROR ============================= 🚫\n");
                    fprintf(stderr, "   Failed to perform decoding\n");
                    printf("====================================================================\n");
                }
            }
            else
            {
                printf("\n🚫 ============================ ERROR ============================= 🚫\n");
                fprintf(stderr, "   Validation of decoding arguments failed\n");
                printf("====================================================================\n");
            }
        }
        else
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            fprintf(stderr, "   Invalid number of arguments for decoding\n");
            printf("====================================================================\n");
            fprintf(stderr, " Usage: %s -d <stego_image.bmp> [optional output.txt]\n", argv[0]);
        }
    }
    // ======================= INVALID OPERATION =======================
    else
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        fprintf(stderr, "   Unsupported operation\n");
        printf("====================================================================\n");
        fprintf(stderr, " Use -e for encoding or -d for decoding\n");
        fprintf(stderr, "   To encode : %s -e <input.bmp> <secret.txt|.c|.sh> [optional output.bmp]\n", argv[0]);
        fprintf(stderr, "   To decode : %s -d <stego_image.bmp> [optional output_file]\n", argv[0]);
    }

    return 0;
}
