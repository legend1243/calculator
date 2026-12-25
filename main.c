#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum { NOP, ADD = '+' } operator;

typedef enum { left_paren, right_paren } brackets;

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

void stack_push(stack *s, token t) {
    if (s->size == s->capacity) { stack_init(s, s->capacity * 2); }
    s->tokens[s->size++] = t;
}

token stack_pop(stack *s) {
    if (s->size < 0) return (token){NaN, 0};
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

void queue_push(fake_queue *s, token t) {
    if (s->size == s->capacity) { queue_init(s, s->capacity * 2); }
    s->tokens[s->size++] = t;
}

token queue_deque(fake_queue *s) {
    if (s->index >= s->size) return (token){NaN, 0};
    return s->tokens[s->index++];
}

void tokenise(stack *tokens, char *s) {
    int i = 0;
    int integer_token = 0;
    int run = true;
    type t;
    while (run) {

        char c = s[i];
        if (c >= '0' && c <= '9') {
            t = INT;
            integer_token = integer_token * 10 + (c - '0');
        } else if (c == ADD) {
            if (!integer_token) {
                stack_push(tokens, (token){t, integer_token});
            } else {
                stack_push(tokens, (token){t, integer_token});
                t = NaN;
                integer_token = 0;
                stack_push(tokens, (token){OPERATION, c});
            }
        } else if (c == ' ') {
        } else if (c == '\0') {
            stack_push(tokens, (token){t, integer_token});
            run = false;
        }
        printf("\ntokens: %d\n", tokens->tokens[tokens->size - 1].type);
        i++;
    }
}

void shunting_yard(fake_queue* q, stack tokens){
    
}

void stack_print(stack *s) {
    printf("stack size: %d\n",s->size);
    printf("Stack : ");
    for (int i = 0; i < s->size; i++) {
        printf("(%d)",s->tokens[i].type);
        if (s->tokens[i].type == INT) {
            printf("%d, ", s->tokens[i].num_int);
        } else if (s->tokens[i].type == OPERATION) {
            printf("%d, ", s->tokens[i].op);
        }
    }
}

int main() {
    char s[] = "1+1";
    stack tokens;
    stack_init(&tokens, 10);
    tokenise(&tokens, s);
    printf("stack_push:%d ",tokens.tokens[tokens.size-2].type);
    stack_print(&tokens);
    free(tokens.tokens);
    return 0;
}