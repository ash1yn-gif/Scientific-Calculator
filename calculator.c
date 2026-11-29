#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

void raw_input(char **input, int *i);
bool check_string(char **input, int size);
bool is_operator_and_space(const char c);

int main(void) {
    char *input;
    int size = 0;
    raw_input(&input, &size);
    printf("%s\n", input);
    bool is_valid;
    if (is_valid = check_string(&input, size)) {
        printf("TRUE\n");
    }
    else {
        printf("FALSE\n");
    }
    free(input);
}

void raw_input(char **input, int *i) {
    printf("Input: ");
    int capacity = 5;
    *input = malloc(capacity * sizeof(char));
    if (*input == NULL) {
        return;
    }
    char c;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (*i + 1 >= capacity) {
            capacity += 5;
            char *temp = realloc(*input, capacity * sizeof(char));
            if (temp == NULL) {
                free(*input);
                return;
            }
            *input = temp;
        }
        (*input)[*i] = c;
        (*i)++;
    }
    (*input)[(*i)] = '\0';
}

bool check_string(char **input, int size) {
    bool is_valid = true;
    for (int i = 0; i < size; i++) {
        if (!(isdigit((*input)[i]) || is_operator_and_space((*input)[i]))) {
            is_valid = false;
        }
    }
    return is_valid;
}

void tokenization() {

}

bool is_operator_and_space(char c) {
    return (c == '+' || c == '-' || c == 'x' || c == '/' || c == ' ');
}

