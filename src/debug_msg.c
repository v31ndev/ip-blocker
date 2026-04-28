#include <stdio.h>
#include "debug_msg.h"

void new_paragraph() {
    printf("\n");
    printf("====================================\n");
    printf("\n");
}

void debug_message(char* message) {
    printf("[ DEBUG ]\t%s\n", message);
}

void info_message(char* message) {
    printf("[ INFO ]\t%s\n", message);
}

void ok_message(char* message) {
    printf("[ OK ]\t%s\n", message);
}

void error_message(char* message) {
    printf("[ ERROR ]\t%s\n", message);
}

void warning_message(char* message) {
    printf("[ WARNING ]\t%s\n", message);
}