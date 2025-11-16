#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int isValidEmail(const char *email) {
    if (!email || email[0] == '\0') return 0;
    const char *at = strchr(email, '@');
    if (!at) return 0;
    if (at == email) return 0;
    if (*(at + 1) == '\0') return 0;
    for (int i = 0; email[i]; i++) if (email[i] == ' ') return 0;
    return 1;
}

int isValidPhone(const char *phone) {
    if (!phone) return 0;
    int len = 0;
    for (int i = 0; phone[i]; i++) {
        if (phone[i] == '\n' || phone[i] == '\r') continue;
        if (!isdigit((unsigned char)phone[i])) return 0;
        len++;
    }
    return len == 10;
}
