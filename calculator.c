#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

typedef enum {
    TOK_NUMBER,
    TOK_OPERATOR,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_FUNC,
} TokenType;

typedef struct {
    TokenType type;
    double value;
    char op;
    char func[16];
} Token;

void raw_input(char **input, int *i);
bool check_string(char **input, int size);
bool is_operator(const char c);
bool is_parentheses(char c);
int tokenization(Token tokens[], char **input, int size);
void print_tokens(const Token tokens[], int size);
int fpostfix(const Token tokens[], Token postfix[], int size);
void evaluate_postfix(const Token postfix[], int count);
int is_lower_precedence(char op, char op1);
int get_precedence(char c);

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
        return 0;
    }
    Token tokens[size];
    int count = tokenization(tokens, &input, size);
    print_tokens(tokens, count);
    Token postfix[size];
    int count1 = fpostfix(tokens, postfix, count);
    evaluate_postfix(postfix, count1);
    for (int i = 0; i < count1; i++) {
        switch (postfix[i].type) {
            case TOK_NUMBER:
                printf("%g\n", postfix[i].value);
                break;
            case TOK_OPERATOR:
                printf("%c\n", postfix[i].op);
                break;
        }
    }
    free(input);
}

int tokenization(Token tokens[], char **input, int size) {
    int i = 0;
    int count = 0;
    while (i < size) {
        if (isspace((*input)[i])) {
            i++;
            continue;
        }
        if (isdigit((*input)[i]) || (*input)[i] == '.') {
            char *endptr;
            tokens[count].type = TOK_NUMBER;
            tokens[count].value = strtod(&(*input)[i], &endptr);
            i = endptr - (*input);
            count++;
        }
        else if (is_operator((*input)[i])) {
            tokens[count].type = TOK_OPERATOR;
            tokens[count].op = (*input)[i];
            i++;
            count++;
        }
        else if ((*input)[i] == '(') {
            tokens[count].type = TOK_LPAREN;
            i++;
            count++;
        }
        else if ((*input)[i] == ')') {
            tokens[count].type = TOK_RPAREN;
            i++;
            count++;
        }
    }
    return count;
}

int fpostfix(const Token tokens[], Token postfix[], int size) {
    int count = 0;
    Token temp_operator[100];
    int operator_count = 0;
    for (int i = 0; i < size; i++) {
        if (tokens[i].type == TOK_NUMBER) {
            postfix[count++] = tokens[i]; 
        }
        else if (tokens[i].type == TOK_OPERATOR) {
            if (operator_count > 0) {
                Token top_operator = temp_operator[operator_count - 1];
                Token current_operator = tokens[i];
                if (top_operator.type == TOK_OPERATOR && is_lower_precedence(current_operator.op, top_operator.op) == 0) {
                    while (operator_count > 0) {
                        postfix[count++] = temp_operator[--operator_count];
                    }
                    temp_operator[operator_count++] = current_operator;
                }
                else if (is_lower_precedence(current_operator.op, top_operator.op) == 2) {
                    postfix[count++] = temp_operator[--operator_count];
                    temp_operator[operator_count++] = current_operator;
                }
                else {
                    temp_operator[operator_count] = tokens[i];
                    operator_count++;
                }
            }
            else {
                temp_operator[operator_count++] = tokens[i];
            }
        }
        else if (tokens[i].type == TOK_LPAREN) {
            temp_operator[operator_count] = tokens[i];
            operator_count++;
        }
        else if (tokens[i].type == TOK_RPAREN) {
            while (operator_count > 0 && temp_operator[operator_count - 1].type != TOK_LPAREN) {
                operator_count--;
                postfix[count++] = temp_operator[operator_count];
            }
            if (operator_count > 0 && temp_operator[operator_count - 1].type == TOK_LPAREN) {
                operator_count--;
            }
        }
    }

    while (operator_count > 0) {
        postfix[count++] = temp_operator[--operator_count];
    }
    return count;
}

void evaluate_postfix(const Token postfix[], int count) {
    int top = 0;
    double result[100];
    int i = 0;
    while (i < count) {

        if (postfix[i].type == TOK_NUMBER) {
            result[top++] = postfix[i++].value;
        }
        else if (postfix[i].type == TOK_OPERATOR) {
            char op = postfix[i++].op;
            double right = result[--top];
            double left = result[--top];
            double output;
            switch (op) {
                case '*':
                    output = left * right;
                    break;
                case '/':
                    output = left / right;
                    break;
                case '+':
                    output = left + right;
                    break;
                case '-':
                    output = left - right;
                    break;
            }
            result[top++] = output;
        }
    }
    printf("result: %f\n", result[top - 1]);
}

void print_tokens(const Token tokens[], int size) {
    printf("\n--- Tokens (%d) ---\n", size);
    for (int i = 0; i < size; i++) {
        switch (tokens[i].type) {
            case TOK_NUMBER:
                printf("[%d] NUMBER:   %g\n", i, tokens[i].value);
                break;
            case TOK_OPERATOR:
                printf("[%d] OPERATOR: %c\n", i, tokens[i].op);
                break;
            case TOK_LPAREN:
                printf("[%d] LPAREN:   (\n", i);
                break;
            case TOK_RPAREN:
                printf("[%d] RPAREN:   )\n", i);
                break;
            case TOK_FUNC:
                printf("[%d] FUNCTION: %s\n", i, tokens[i].func);
                break;
        }
    }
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
        if (!(isdigit((*input)[i]) || is_operator((*input)[i]) || (*input)[i] == ' ' || is_parentheses((*input)[i]))) {
            is_valid = false;
        }
    }
    return is_valid;
}

bool is_operator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

bool is_parentheses(char c) {
    return (c == '(' || c == ')');
}

int is_lower_precedence(char op, char op1) {
    int op_precedence = get_precedence(op);
    int op1_precedence = get_precedence(op1);
    if (op_precedence < op1_precedence) {
        return 0;
    }
    else if (op_precedence > op1_precedence) {
        return 1;
    }
    else {
        return 2;
    }
}

int get_precedence(char op) {
    switch (op)
    {
        case '^':
            return 3;
        case '*':
        case '/':
            return 2;
        case '+':
        case '-':
            return 1;
    }
    return 4;
}
