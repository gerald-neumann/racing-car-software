#ifndef RC1_COMMON_FAULT_H
#define RC1_COMMON_FAULT_H

/* A fault of class 1 leads to the safe state (FZKI70B). */
typedef enum {
    FAULT_NONE,
    FAULT_CLASS_1,
    FAULT_CLASS_2
} fault_class_t;

#endif
