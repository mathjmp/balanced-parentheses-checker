#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct stack {
    char *data;
    int capacity;
    int top;
} stack;

stack* new_stack(int capacity);
void push(stack *s, char c);
char pop(stack *s);
char peek(stack *s);
int is_full(stack *s);
int is_empty(stack *s);
int is_opening_bracket(char c);
int is_closing_bracket(char c);
int matches(char a, char b);
void print_stack(stack *s);
int is_balanced(const char *expression, stack *s);

int main() {
    
    char *expression = "(((((((((())))))))))";
    int capacity = strlen(expression);
    stack *s = new_stack(capacity);
    int is_exp_balanced = is_balanced(expression, s);        

    if (is_exp_balanced) {
        printf("stack is balanced\n");
    } else {
        printf("stack is not balanced\n");
    }

    print_stack(s);
 
    free(s->data);
    free(s);
    return 0;
}


stack* new_stack(int capacity) {
    
    stack *s = malloc(sizeof(stack));
    s->top = 0;
    s->capacity = capacity;
    s->data = malloc(capacity * sizeof(char));
    
    return s;
}

int is_balanced(const char *expression, stack *s) {
    
    int length = strlen(expression);

    for (int index = 0; index < length; index++) {
        
        char c = expression[index];
        
        if (is_opening_bracket(c)) {
            push(s, c);
            continue;
        }

        if (is_closing_bracket(c)) {
            
            if (is_empty(s)) {
                return 0;
            }

            if (!matches(peek(s), c)) {
                return 0;
            }

            char popped = pop(s);
            printf("%c popped out from stack\n", popped);
        }
    }

    return is_empty(s);
}
void push(stack *s, char c) {
    
    if (is_full(s)) {
        printf("stack is full\n");
        exit(1);
    }

    int index = s->top;
    s->data[index] = c;
    s->top += 1;
}

char peek(stack *s) {
    
    if (is_empty(s)) {
        printf("stack is empty\n");
        exit(1);
    }

    int index = s->top - 1;
    return s->data[index];
}

char pop(stack *s) {
    
    if (is_empty(s)) {
        printf("stack is empty\n");
        exit(1);
    }

    int index = s->top - 1;
    char v = s->data[index];
    s->top -= 1;
    return v;
}

int is_empty(stack *s) {
    
    return s->top == 0;
}

int is_full(stack *s) {
    
    return s->top == s->capacity;
}

int is_opening_bracket(char c) {
    
    return c == '(' || c == '[' || c == '{';
}

int is_closing_bracket(char c) {

    return c == ')' || c == ']' || c == '}';
}

int matches(char start_c, char end_c) {
    
    if (start_c == '(' && end_c == ')') {
        return 1;
    }

    if (start_c == '[' && end_c == ']') {
        return 1;
    }

    if (start_c == '{' && end_c == '}') {
        return 1;
    }
    
    return 0;
}

void print_stack(stack *s) {
    
    for (int index = s->top - 1; index >= 0; index--) {
        printf("[%c] ", s->data[index]);
    }

    printf("\n");
}
