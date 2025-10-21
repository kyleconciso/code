#define SCAN_SIZE 512

#include <stdio.h>



enum TokenType {NUMBER, IDENT, IF, INVALID};

struct Token {
	enum TokenType type;
	char value[SCAN_SIZE];
};

// DFA
enum TokenType S_IDENT(FILE* src, int to, char *v) {
	int c = fgetc(src);
	if ((c>=65) && (c<=122)) {
		printf("%c,",c);
		v[to] = c;
		return S_IDENT(src, to+1, v);
	} else {
		v[to] = 0;
		return IDENT;
	}
}


enum TokenType S_START(FILE* src, int to, char *v) {
	int c = fgetc(src);
	fseek(src, -1, SEEK_CUR);
	v[to] = c;
	if ((c>=65) && (c<=122)) {
		return S_IDENT(src, to+1, v);
	} else {
		// ideally terminate whole process here
		printf("!");
		fgetc(src);
		v[to] = 0;
		return INVALID;
	}
}

int main(int argc, char *argv[]){
	// Open file
	FILE* src = fopen(argv[1], "r");
	if (!src) { perror("File opening failed"); return 1;}

	
	// Reader
	do {
		printf("\n[%d]",ftell(src)+1);
		char nextValue[SCAN_SIZE];
		enum TokenType nextType = S_START(src, 0, nextValue);
		fseek(src, -1, SEEK_CUR);
		printf("| FINISH: %s, TOKEN: %d [%d]", nextValue,nextType,ftell(src)+1);	

	} while (!feof(src));


	// Cleanup
	fclose(src);
	printf("%s","Done");
}
