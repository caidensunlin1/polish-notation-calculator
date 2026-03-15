#include <stdio.h>
#include <stdlib.h> /* for atof() */
#include <math.h>
#include <ctype.h>

#define MAXOP 100
#define NUMBER '0' /* signal that a number was found */

int getop(char[]);
void push(double);
double pop(void);
void swap(char s[]);

int main() {
	int type;
	double op2;
	char s[MAXOP];

	double memory = 0;
	int memoryState=0;
	double result = 0;
	while ((type = getop(s)) != EOF) {
    	switch (type) {
        	case NUMBER:
            	push(atof(s));
            	break;
        	case '+':
            	push(pop() + pop());
            	break;
        	case '*':
            	push(pop() * pop());
            	break;
        	case '-':
            	swap(s);
            	push(pop() - pop());
            	break;
        	case '/':
            	op2 = pop();
            	if (op2 != 0.0)
                	push(pop() / op2);
            	else
                	printf("error: zero divisor\n");
            	break;
        	case '%':
            	op2 = pop();
            	if (op2 != 0.0)
                	push(fmod(pop(), op2));
            	else
                	printf("error: zero divisor\n");
            	break;
        	case 'S':
        		push(sin(pop()));
        		break;
        	case 'E':
        		push(exp(pop()));
        		break;
        	case 'P':
        		op2 = pop();
        		push(pow(pop(), op2));
        		break;
			case 'M':
				if(memoryState ==0){
					memoryState =1;
				}
				else{
					push(memory);
				}
				break; 
        	case '\n':
				result =0;
				if(memoryState ==1){
					printf("\t%.8g\n", result);
					memoryState =2;
				}
				else if(memoryState ==2){
					result = pop();
					memory = result;
					printf("\t%.8g\n", result);
				}
				else{
					result = pop();
            		printf("\t%.8g\n", result);
				}
            	break;
        	default:
            	printf("error: unknown command %s\n", s);
            	break;
    	}
	}
	return 0;
}


#define MAXVAL 100

int sp = 0;
double val[MAXVAL];

void push(double f) {
	if (sp < MAXVAL)
    	val[sp++] = f;
	else
    	printf("error: stack full, can't push %g\n", f);
}

double pop(void) {
	if (sp > 0)
    	return val[--sp];
	else {
    	printf("error: stack empty\n");
    	return 0.0;  // Safely return 0 if the stack is empty
	}
}


int getch(void);
void ungetch(int);

int getop(char s[]) {
	int i = 0, c, next;

	// Gets the next char, then makes s[1] the null terminator.
	while ((s[0] = c = getch()) == ' ' || c == '\t')
    	;
	s[1] = '\0';

	if (c == '-') {
    	next = getch();
    	if (isdigit(next) || next == '.') {
        	
        	s[i = 1] = next; // Sets the array elements to digits
        	while (isdigit(s[i +=1] = c = getch()))  
            	;

			// decimal case
        	if (c == '.') {                    
            	while (isdigit(s[++i] = c = getch()))
                	;
        	}
        	s[i] = '\0'; // Sets null terminator.

        	if (c != EOF) ungetch(c);
        	return NUMBER;
    	} else {
        	// It's a subtraction operator
        	ungetch(next);
        	return c;
    	}
	} else if (!isdigit(c) && c != '.') {
    	// Not a number or '-', so return as an operator
    	return c;
	}

	// Collect integer part
	if (isdigit(c))
    	while (isdigit(s[++i] = c = getch()))
        	;

	// Collect fraction part
	if (c == '.')
    	while (isdigit(s[++i] = c = getch()))
        	;

	s[i] = '\0';
	if (c != EOF)
    	ungetch(c);
	return NUMBER;
}

// character buffer implementation
#define BUFSIZE 100

char buf[BUFSIZE];
int bufp = 0;

int getch(void) {
	return (bufp > 0) ? buf[--bufp] : getchar();
}

void ungetch(int c) {
	if (bufp >= BUFSIZE) {
    	printf("ungetch: too many characters\n");
	} else {
    	buf[bufp++] = c;
	}
}

/**swaps top with the penultimate element */
void swap(char s[]){
	double penultimate =pop();
	double top = pop();
	push(penultimate);
	push(top);
}
