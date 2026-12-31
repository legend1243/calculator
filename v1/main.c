#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef enum {
    NOP,       //
    ADD = '+', //
    SUB = '-', //
    MUL = '*', //
    DIV = '/', //
    EXP = '^'  //
} operator;

int precedence(operator op) {
    switch (op) {
        case ADD: return 1;
        case SUB: return 1;
        case MUL: return 2;
        case DIV: return 2;
        case EXP: return 3;
        default: return 0;
    }
}

int isOperator(char c) {
    switch (c) {
        case ADD:
        case SUB:
        case MUL:
        case DIV:
        case EXP: return 1;
        default: return 0;
    }
}

typedef enum { left_paren = '(', right_paren = ')' } brackets;

typedef enum {
    NaN,
    INT,
    FLOAT,
    OPERATION,
    BRACKET,
} type;

typedef struct {
    type type;
    union {
        int num_int;
        float num_float;
        operator op;
        brackets bracket;
    };
} token;

typedef struct {
    int size;
    int capacity;
    token *tokens;
} stack;

void stack_init(stack *s, int capacity) {
    s->capacity = capacity;
    s->size = 0;
    s->tokens = calloc(s->capacity, sizeof(token));
}

void stack_resize(stack *s, int capacity) {

    token *tokens = realloc(s->tokens, sizeof(token) * capacity);
    if (!tokens) return;
    s->tokens = tokens;
    s->capacity = capacity;
}

void stack_push(stack *s, token t) {
    if (s->size == s->capacity) { stack_resize(s, s->capacity * 2); }
    s->tokens[s->size++] = t;
}

token stack_pop(stack *s) {
    if (s->size <= 0) return (token){NaN, 0};
    s->size--;
    return s->tokens[s->size];
}

typedef struct {
    int size;
    int index;
    int capacity;
    token *tokens;
} fake_queue;

void queue_init(fake_queue *s, int capacity) {
    s->capacity = capacity;
    s->size = 0;
    s->index = 0;
    s->tokens = calloc(s->capacity, sizeof(token));
}

void queue_resize(fake_queue *s, int capacity) {

    token *tokens = realloc(s->tokens, sizeof(token) * capacity);
    if (!tokens) return;
    s->tokens = tokens;
    s->capacity = capacity;
}

void queue_push(fake_queue *s, token t) {
    if (s->size == s->capacity) { queue_resize(s, s->capacity * 2); }
    s->tokens[s->size++] = t;
}

token queue_deque(fake_queue *s) {
    if (s->index >= s->size) return (token){NaN, 0};
    return s->tokens[s->index++];
}

void tokenise(stack *tokens, char *s) {
    int i = 0;
    int run = true;
    while (run) {
        char c = s[i];
        if (c == ' ') {
            // do nothing
            i++;
        } else if (c >= '0' && c <= '9') {
            type t = INT;
            int value_token = 0;
            while ((s[i] >= '0' && s[i] <= '9')) {
                c = s[i];
                value_token = value_token * 10 + (c - '0');
                i++;
            }

            stack_push(tokens, (token){t, value_token});

        } else if (c == 'f') {
            type t = FLOAT;
            float value_token = 0.0f;
            int before_dot = 0;
            float divisor = 10.0f;
            i++;
            while ((s[i] >= '0' && s[i] <= '9') || s[i] == '.') {
                c = s[i];
                if (c == '.')
                    if (!before_dot) {
                        before_dot = 1;
                    } else {
                        printf("Why do u put double '.'?\n");
                        return;
                        // exit(1);
                    }
                else if (!before_dot) {
                    value_token = value_token * 10.0f + (float)(c - '0');
                } else {
                    value_token += (float)(c - '0') / divisor;
                    divisor *= 10.0f;
                }
                i++;
            }
            token tkn;
            tkn.type = t;
            tkn.num_float = value_token;
            stack_push(tokens, tkn);

        } else if (c == 'E') {
            token tkn;
            tkn.type = FLOAT;
            tkn.num_float = 2.718281828f;
            stack_push(tokens, tkn);
            i++;
        } else if (c == 'P') {
            i++;
            if (s[i] == 'I') {
                token tkn;
                tkn.type = FLOAT;
                tkn.num_float = 3.1415926535f;
                stack_push(tokens, tkn);
            } else {
                printf("Do you mean PI?\n");
                return;
            }
            i++;
        } else if (isOperator(c)) {
            stack_push(tokens, (token){OPERATION, c});
            i++;
        } else if (c == '(' || c == ')') {
            stack_push(tokens, (token){BRACKET, c});
            i++;
        } else if (c == '\0' || c == '\n') {
            run = false;
            break;
        } else {
            printf("stupid char: '%c' (%d) at index %d\n", c, c, i);
            i++;
        }
    }
}

void shunting_yard(fake_queue *out_q, stack tokens) {
    stack op_stack;
    stack_init(&op_stack, tokens.size / 2);
    for (int i = 0; i < tokens.size; i++) {
        token t = tokens.tokens[i];
        switch (t.type) {
            case INT:
            case FLOAT: queue_push(out_q, t); break;
            case BRACKET:
                if (t.bracket == left_paren) {
                    stack_push(&op_stack, t);
                } else {
                    while (op_stack.size > 0 &&
                           op_stack.tokens[op_stack.size - 1].bracket !=
                               left_paren) {
                        queue_push(out_q, stack_pop(&op_stack));
                    }
                    if (op_stack.tokens[op_stack.size - 1].bracket !=
                        left_paren) {
                        printf("L'paren missing, error");
                        break;
                    }
                    stack_pop(&op_stack);
                }
                break;
            case OPERATION:
                while (op_stack.size > 0) {
                    token t_end = op_stack.tokens[op_stack.size - 1];
                    if (precedence(t_end.op) >= precedence(t.op)) {
                        queue_push(out_q, stack_pop(&op_stack));
                    } else {
                        break;
                    }
                }
                stack_push(&op_stack, t);
                break;
            default: break;
        }
    }
    while (op_stack.size > 0) {
        token t = stack_pop(&op_stack);
        queue_push(out_q, t);
    }
}

token operation_int(token a, token b, operator op) {
    token result;
    result.type = INT;
    switch (op) {
        case ADD: result.num_int = a.num_int + b.num_int; break;
        case SUB: result.num_int = a.num_int - b.num_int; break;
        case MUL: result.num_int = a.num_int * b.num_int; break;
        case DIV: result.num_int = a.num_int / b.num_int; break;
        case EXP:
            result.num_int = 1;
            for (int i = 0; i < b.num_int; i++) { result.num_int *= a.num_int; }
            break;
        default: break;
    }
    return result;
}

token operation_float(token a, token b, operator op) {
    token result;
    result.type = FLOAT;
    float va = a.type == FLOAT ? a.num_float : (float)a.num_int;
    float vb = b.type == FLOAT ? b.num_float : (float)b.num_int;

    switch (op) {
        case ADD: result.num_float = va + vb; break;
        case SUB: result.num_float = va - vb; break;
        case MUL: result.num_float = va * vb; break;
        case DIV: result.num_float = va / vb; break;
        case EXP: result.num_float = powf(va, vb); break;
        default: break;
    }
    return result;
}

token postfix_run(fake_queue *in_q) {
    stack s;
    stack_init(&s, 100);
    for (int i = 0; i < in_q->size; i++) {
        token t = in_q->tokens[i];
        if (t.type == INT || t.type == FLOAT) {
            stack_push(&s, t);
        } else if (t.type == OPERATION) {
            token b = stack_pop(&s);
            token a = stack_pop(&s);
            token result;
            if (a.type == INT && b.type == INT) {
                result = operation_int(a, b, t.op);
            } else {
                result = operation_float(a, b, t.op);
            }
            stack_push(&s, result);
        }
    }
    return stack_pop(&s);
}

void stack_print(stack *s) {
    printf("stack size: %d\n", s->size);
    printf("Stack : ");
    for (int i = 0; i < s->size; i++) {
        printf("(%d)", s->tokens[i].type);

        if (s->tokens[i].type == INT) {
            printf("%d, ", s->tokens[i].num_int);
        } //
        else if (s->tokens[i].type == OPERATION) {
            printf("%d, ", s->tokens[i].op);
        }
    }
    printf("\n");
}

void result_print(token result) {
    if (result.type == INT) {
        printf("result: %d\n", result.num_int);
    } else if (result.type == FLOAT) {
        printf("result: %.5f\n", result.num_float);
    } else {
        printf("INVALID token\n");
        return;
        //exit(1);
    }//
}

int main() {
    printf("================================================\n");
    printf("                   CALCULATOR                   \n");
    printf("================================================\n");
    printf("Operators: +, -, *, /, ^, ( )\n");
    printf("Constants: E, PI\n");
    printf("Numbers:   prefix floats with 'f' (e.g., f2.5)\n");
    printf("Note:      No consecutive operators (e.g., 1+-2)\n");
    printf("           or negative exponents (e.g., 2^-3).\n");
    printf("           Chained ops are fine (e.g., 1+2-3).\n");
    printf("Exit:      press 'q' to quit\n");
    printf("================================================\n\n");
    while (true) {
        char s[256];
        printf("Enter expression:");
        fgets(s, sizeof(s), stdin);
        if (s[0] == 'q') {
            printf("EXIT NOW...\n");
            break;
        }
        stack tokens;
        stack_init(&tokens, 1);
        tokenise(&tokens, s);

        fake_queue q;
        queue_init(&q, 100);
        shunting_yard(&q, tokens);
        token result = postfix_run(&q);
        result_print(result);
        free(tokens.tokens);
    }
    return 0;
}