/******************************************************************************

                            Online C Compiler.
                Code, Compile, Run and Debug C program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <stdio.h>
#include <ctype.h>

#define SIZE 50

char stack[SIZE];
int top = -1;

void push(char elem) {
    if (top >= SIZE - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack[++top] = elem;
}

char pop() {
    if (top < 0) {
        printf("Stack Underflow\n");
        return '\0';
    }
    return stack[top--];
}

int pr(char symbol) {
    if (symbol == '^') {
        return 3;
    } else if (symbol == '*' || symbol == '/') {
        return 2;
    } else if (symbol == '+' || symbol == '-') {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char infix[SIZE], postfix[SIZE], ch, elem;
    int i = 0, k = 0;

    printf("Enter Infix Expression: ");
    if (scanf("%49s", infix) != 1) {
        return 1;
    }

    push('#');

    while ((ch = infix[i++]) != '\0') {
        if (ch == '(') {
            push(ch);
        } else if (isalnum((unsigned char)ch)) {
            postfix[k++] = ch;
        } else if (ch == ')') {
            while (stack[top] != '(' && stack[top] != '#') {
                postfix[k++] = pop();
            }
            elem = pop();
        } else {
            while (ch == '^' ? pr(stack[top]) > pr(ch) : pr(stack[top]) >= pr(ch)) {
                postfix[k++] = pop();
            }
            push(ch);
        }
    }

    while (stack[top] != '#') {
        postfix[k++] = pop();
    }

    postfix[k] = '\0';
    printf("\nPostfix Expression = %s\n", postfix);

    return 0;
}