/* Name: Shivraj Dasarwar
   Date: 30/07/2025
   Project: Stegnography project
*/
#ifndef TYPES_H
#define TYPES_H

/* User defined types */
typedef unsigned int uint; // Shorthand alias for unsigned int

/* Status will be used in fn. return type */
typedef enum
{
    e_success,   // Operation completed successfully
    e_failure    // Operation failed
} Status;

typedef enum
{
    e_encode,        // Encoding operation
    e_decode,        // Decoding operation
    e_unsupported    // Unsupported operation
} OperationType;

#endif
