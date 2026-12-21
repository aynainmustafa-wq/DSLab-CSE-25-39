#include <stdio.h>
#include <string.h>

int length(char str[]);
void strcopy(char str1[], char str2[]);
void reverse(char str[]);
void palindrome(char str[]);
void compare(char str1[]);
void concat(char str1[]);

int ptr_length(char *str);
void ptr_strcopy(char *str1, char *str2);
void ptr_reverse(char *str);
void ptr_palindrome(char *str);
void ptr_compare(char *str);
void ptr_concat(char *str1, char *str2);

static void trim_newline(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n') {
        s[n - 1] = '\0';
    }
}

int main() {
    char str[256];
    printf("Enter primary text: ");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        return 1;
    }
    trim_newline(str);

    printf("String Length = %d\n", length(str));

    char str2[256];
    strcopy(str, str2);

    reverse(str);
    palindrome(str);
    compare(str);
    concat(str);

    printf("\n\nUsing Pointers\n\n");

    char strg[256];
    printf("Enter secondary text: ");
    if (fgets(strg, sizeof(strg), stdin) == NULL) {
        return 1;
    }
    trim_newline(strg);

    printf("Length of String = %d\n", ptr_length(strg));

    char strg2[256];
    ptr_strcopy(strg, strg2);

    ptr_reverse(strg);
    ptr_palindrome(strg);
    ptr_compare(strg);

    char strg3[128];
    printf("Enter suffix to append: ");
    if (fgets(strg3, sizeof(strg3), stdin) == NULL) {
        return 1;
    }
    trim_newline(strg3);

    ptr_concat(strg, strg3);

    return 0;
}

int length(char str[]) {
    int len = 0;
    while (str[len] != '\0' && str[len] != '\n') {
        len++;
    }
    return len;
}

void strcopy(char str1[], char str2[]) {
    int len = length(str1);
    for (int i = 0; i < len; i++) {
        str2[i] = str1[i];
    }
    str2[len] = '\0';
    printf("Copied String: %s\n", str2);
}

void concat(char str1[]) {
    char str2[128];
    printf("Enter suffix to concatenate: ");
    if (fgets(str2, sizeof(str2), stdin) == NULL) {
        return;
    }
    trim_newline(str2);

    int len1 = length(str1);
    int len2 = length(str2);
    int max_append = 255 - len1;
    if (max_append < 0) {
        max_append = 0;
    }
    if (len2 > max_append) {
        len2 = max_append;
    }

    for (int i = 0; i < len2; i++) {
        str1[len1 + i] = str2[i];
    }
    str1[len1 + len2] = '\0';
    printf("Concatenated String: %s\n", str1);
}

void compare(char str1[]) {
    char str2[256];
    int flag = 1;

    printf("Enter text to compare: ");
    if (fgets(str2, sizeof(str2), stdin) == NULL) {
        return;
    }
    trim_newline(str2);

    int len1 = length(str1);
    int len2 = length(str2);
    if (len1 != len2) {
        flag = 0;
    } else {
        for (int i = 0; i < len1; i++) {
            if (str1[i] != str2[i]) {
                flag = 0;
                break;
            }
        }
    }

    if (flag) {
        printf("Equal Strings\n");
    } else {
        printf("Not Equal Strings\n");
    }
}

void palindrome(char str[]) {
    int start = 0;
    int end = length(str) - 1;
    int flag = 1;

    while (start < end) {
        if (str[start] != str[end]) {
            flag = 0;
            break;
        }
        start++;
        end--;
    }

    if (flag) {
        printf("Given String is a Palindrome\n");
    } else {
        printf("Given String is Not a Palindrome\n");
    }
}

void reverse(char str[]) {
    int len = length(str);
    printf("Reversed String: ");
    for (int i = len - 1; i >= 0; i--) {
        printf("%c", str[i]);
    }
    printf("\n");
}

int ptr_length(char *str) {
    int len = 0;
    while (*str != '\0' && *str != '\n') {
        str++;
        len++;
    }
    return len;
}

void ptr_strcopy(char *str1, char *str2) {
    char *p = str2;
    while (*str1 != '\0' && *str1 != '\n') {
        *str2 = *str1;
        str1++;
        str2++;
    }
    *str2 = '\0';
    printf("Copied String: %s\n", p);
}

void ptr_concat(char *str1, char *str2) {
    int len1 = ptr_length(str1);
    int len2 = ptr_length(str2);
    int max_append = 255 - len1;
    if (max_append < 0) {
        max_append = 0;
    }
    if (len2 > max_append) {
        len2 = max_append;
    }

    for (int i = 0; i < len2; i++) {
        *(str1 + len1 + i) = *(str2 + i);
    }
    *(str1 + len1 + len2) = '\0';
    printf("Concatenated String: %s\n", str1);
}

void ptr_compare(char *str) {
    char str2[256];
    char *p = str2;
    int flag = 1;

    printf("Enter text to compare: ");
    if (fgets(str2, sizeof(str2), stdin) == NULL) {
        return;
    }
    trim_newline(str2);

    while (*str != '\0' && *p != '\0') {
        if (*str != *p) {
            flag = 0;
            break;
        }
        str++;
        p++;
    }
    if (flag && (*str != '\0' || *p != '\0')) {
        flag = 0;
    }

    if (flag) {
        printf("Equal Strings\n");
    } else {
        printf("Not Equal Strings\n");
    }
}

void ptr_palindrome(char *str) {
    char *start = str;
    char *end = str + ptr_length(str) - 1;
    int flag = 1;

    while (start < end) {
        if (*start != *end) {
            flag = 0;
            break;
        }
        start++;
        end--;
    }

    if (flag) {
        printf("Given String is a Palindrome\n");
    } else {
        printf("Given String is Not a Palindrome\n");
    }
}

void ptr_reverse(char *str) {
    int len = ptr_length(str);
    char *end = str + len - 1;

    printf("String in Reverse: ");
    while (len > 0 && end >= str) {
        printf("%c", *end);
        end--;
        len--;
    }
    printf("\n");
}
