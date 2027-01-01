#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
    scope
*/
// error
typedef enum {
    ERR_OK,
    ERR_STRINGALLOCFAIL,
    ERR_STRINGEMPTY,
    ERR_STRINGNOTFOUND,
    ERR_STRINGOUTOFBOUNDS,
    ERR_FILENOTFOUND,
    ERR_INVALIDTOKEN
} error;

// string struct
typedef struct {
    size_t size;
    size_t capacity;
    char *text;
} string;

error string_init(string *s, size_t capacity) {
    s->text = calloc(capacity, sizeof(char));
    if (!s->text) return ERR_STRINGALLOCFAIL;
    s->capacity = capacity;
    s->size = 0;
    return ERR_OK;
}

error string_init_text(string *s, char *c) {
    size_t len = strlen(c);
    size_t capacity = len * 2;
    if (!capacity) return ERR_STRINGEMPTY;

    s->text = calloc(capacity, sizeof(char));
    if (!s->text) return ERR_STRINGALLOCFAIL;
    memcpy(s->text, c, sizeof(char) * capacity);

    s->capacity = capacity;
    s->size = len;
    return ERR_OK;
}

error string_resize(string *s, size_t new_capacity) {
    if (new_capacity == 0) new_capacity = 1;
    char *temp = realloc(s->text, new_capacity * sizeof(char));
    if (!temp) return ERR_STRINGALLOCFAIL;
    s->text = temp;
    s->capacity = new_capacity;
    return ERR_OK;
}

error string_append(string *s, char c) {
    if (s->size >= s->capacity - 1) {
        error e = string_resize(s, s->capacity * 2);
        if (e) return e;
    }
    s->text[s->size++] = c;
    s->text[s->size] = '\0';
    return ERR_OK;
}

error string_slice_Xcopy(string *dst, string *src, size_t index, size_t size) {
    if (!dst || !src || !src->text) return ERR_STRINGNOTFOUND;
    if (index >= src->size) return ERR_STRINGOUTOFBOUNDS;

    dst->text = src->text + index;
    dst->size = size;
    dst->capacity = size;
    return ERR_OK;
}

error string_copy(string *dst, string *src) {
    if (!dst || !src || !src->text) return ERR_STRINGNOTFOUND;

    memcpy(dst->text, src->text, src->size);
    if (!dst->text) return ERR_STRINGALLOCFAIL;
    dst->size = src->size;
    dst->capacity = src->size;
    return ERR_OK;
}

void string_free(string *s) {
    s->capacity = 0;
    s->size = 0;
    free(s->text);
}

// file io

// tokens
typedef enum {
    NOP,
    EQ = '=',
    ADD = '+',
    SUB = '-',
    MUL = '*',
    DIV = '/',
    EXP = '^'
} OP;

typedef enum {
    LPAREN = '(',
    RPAREN = ')',
} BRCK;

typedef enum {
    INT,
    FLOAT,
    OPERATOR,
    BRACKET,
    LINEBREAK,
    VARNAME // future extension
} token_type;

typedef struct {
    token_type type;
    union {
        string variable; // future extension
        int num_int;
        float num_float;
        OP operator;
        BRCK bracket;
    };
} token;

typedef struct {
    size_t size;
    size_t capacity;
    token *tokens;
} list;

error list_init(list *l, size_t capacity) {
    l->tokens = calloc(capacity, sizeof(char));
    if (!l->tokens) return ERR_STRINGALLOCFAIL;
    l->capacity = capacity;
    l->size = 0;
    return ERR_OK;
}

error list_resize(list *l, size_t new_capacity) {
    token *temp = realloc(l->tokens, new_capacity * sizeof(token));
    if (!temp) return ERR_STRINGALLOCFAIL;
    l->tokens = temp;
    l->capacity = new_capacity;
    return ERR_OK;
}

error list_append(list *l, token t) {
    if (l->size >= l->capacity - 1) {
        error e = list_resize(l, l->capacity * 2);
        if (e) return e;
    }
    l->tokens[l->size++] = t;
    return ERR_OK;
}

// tokeniser
char peek(string *s, size_t index, size_t offset) {
    return s->text[index + offset];
}

int match(string *s, size_t *index, char expected) {
    if (peek(s, *index, 0) == expected) {
        index++;
        return true;
    }
    return false;
}

error parse_float(token *t, string *s) {
    int i = 0;
    token_type type = FLOAT;
    float value_token = 0.0f;
    int before_dot = 0;
    float divisor = 10.0f;
    while ((s->text[i] >= '0' && s->text[i] <= '9') || s->text[i] == '.') {
        char c = s->text[i];
        if (c == '.')
            if (!before_dot) {
                before_dot = 1;
            } else {
                printf("Why do u put double '.'?\n");
                return ERR_INVALIDTOKEN;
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
    t->type = type;
    t->num_float = value_token;
    return ERR_OK;
}

error parse_int(token *t, string *s) {
    int i = 0;
    token_type type = INT;
    int value_token = 0;
    while ((s->text[i] >= '0' && s->text[i] <= '9')) {
        value_token = value_token * 10 + (s->text[i] - '0');
        i++;
    }

    t->type = type;
    t->num_int = value_token;
    return ERR_OK;
}

int is_alphabet(char c) {
    return (c <= 'a' && c >= 'z') || (c <= 'A' && c >= 'Z') || c == '_';
}

error tokeniser(list *tokens, string *s) {
    size_t i = 0;
    while (i < s->size || peek(s, i, 0) != '\0') {
        size_t start = i;
        char c = peek(s, i, 0);
        if (c == ' ') {
            // ignore
            i++;
            continue;

        } else if (c >= '0' && c <= '9') {
            token_type type = INT;
            i++;
            // check till the last digit of int
            while (s->text[i] >= '0' && s->text[i] <= '9') { i++; }
            // check if its a float
            if (s->text[i] == '.') {
                type = FLOAT;
                i++; // we need the '.' to determine the fp
                while (s->text[i] >= '0' && s->text[i] <= '9') {
                    i++;
                } // check till last digit
            }
            string temp;
            token t;

            string_slice_Xcopy(&temp, s, start, i - start);
            if (type == FLOAT) {
                parse_float(&t, &temp);
                list_append(tokens, t);
            } else {
                parse_int(&t, &temp);
                list_append(tokens, t);
            }

        } else if (is_alphabet(c)) {
            // skip this for now

        } else {
            token t;
            // clang-format off
            switch (c)
            {
                
            case '+': t.type = OPERATOR;t.operator = ADD;   break;
            case '-': t.type = OPERATOR;t.operator = SUB;   break;
            case '*': t.type = OPERATOR;t.operator = MUL;   break;
            case '/': t.type = OPERATOR;t.operator = DIV;   break;
            case '^': t.type = OPERATOR;t.operator = EXP;   break;
            case '(': t.type = BRACKET; t.bracket = LPAREN; break;
            case ')': t.type = BRACKET; t.bracket = RPAREN; break;
            case '=' :t.type = OPERATOR;t.operator = NOP;   break;
            case '\n':t.type = LINEBREAK;  break;
            default: break;
                
            }
            // clang-format on
        }
    }
    return ERR_OK;
}

// pratt-parsing

// tree-walker anakin

int main() {
    string s;
    string_init_text(&s, "12.3");
    token t;
    parse_float(&t, &s);
    printf("%f", t.num_float);
    string_free(&s);
    return 0;
}