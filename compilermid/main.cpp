#include <cstdio>
#include <cctype>
#include <cstring>
#include <iostream>
using namespace std;

bool isOperator(char ch) {
    char operators[] = "+-*/%=<>!&|";
    for(int i = 0; operators[i] != '\0'; i++) {
        if(ch == operators[i]) return true;
    }
    return false;
}

bool isSeparator(char ch) {
    char separators[] = "(){}[];,";
    for(int i = 0; separators[i] != '\0'; i++) {
        if(ch == separators[i]) return true;
    }
    return false;
}

bool isKeyword(char* word) {
    const char* keywords[] = {
        "int", "return", "if", "else", "while", "for",
        "do", "break", "continue", "void", "char", "float",
        "double", "const", "main", "cout"
    };
    for(int i = 0; i < 16; i++) {
        if(strcmp(word, keywords[i]) == 0) return true;
    }
    return false;
}

int main() {
    // Task 1: Read and print content of external text file
    FILE* inputFile = fopen("input.txt", "r");
    if(inputFile == NULL) {
        cout << "input.txt not found. Creating it with default content..." << endl;
    } else {
        cout << "Task 1 - Content of input.txt:" << endl;
        int c;
        while((c = fgetc(inputFile)) != EOF) {
            putchar(c);
        }
        fclose(inputFile);
        cout << "\n" << endl;
    }

    // Task 2: Replace content with the given code
    FILE* outputFile = fopen("input.txt", "w");
    if(outputFile == NULL) {
        cerr << "Error: Cannot open input.txt for writing!" << endl;
        return 1;
    }
    const char* code = "int main(){\n int x;\nx=10;\ncout<<\"Hello World\"<<;\nreturn 0;\n}";
    fprintf(outputFile, "%s", code);
    fclose(outputFile);
    cout << "Task 2 - Code has been written to input.txt\n" << endl;

    // Task 3: Identify tokens from the code
    cout << "Task 3 - Tokens identified:" << endl;

    FILE* tokenFile = fopen("input.txt", "r");
    if(tokenFile == NULL) {
        cerr << "Error: Cannot open input.txt for token analysis!" << endl;
        return 1;
    }

    char token[100];
    int tokenIndex = 0;
    int lineNum = 1;
    int c;

    cout << "Line " << lineNum << ":" << endl;

    while((c = fgetc(tokenFile)) != EOF) {
        char ch = (char)c;
        if(isalnum(ch) || ch == '_') {
            token[tokenIndex++] = ch;
        } else {
            if(tokenIndex > 0) {
                token[tokenIndex] = '\0';
                if(isKeyword(token)) {
                    cout << "  Keyword: " << token << endl;
                } else if(isdigit(token[0])) {
                    cout << "  Constant: " << token << endl;
                } else {
                    cout << "  Identifier: " << token << endl;
                }
                tokenIndex = 0;
            }
            if(isOperator(ch)) {
                cout << "  Operator: " << ch << endl;
            } else if(isSeparator(ch)) {
                cout << "  Separator: " << ch << endl;
            } else if(ch == '\n') {
                lineNum++;
                cout << "\nLine " << lineNum << ":" << endl;
            } else if(ch == '"') {
                char str[100];
                int strIndex = 0;
                str[strIndex++] = ch;
                int sc;
                while((sc = fgetc(tokenFile)) != EOF && (char)sc != '"') {
                    str[strIndex++] = (char)sc;
                }
                if(sc != EOF) {
                    str[strIndex++] = '"';
                    str[strIndex] = '\0';
                    cout << "  String: " << str << endl;
                }
            }
        }
    }

    if(tokenIndex > 0) {
        token[tokenIndex] = '\0';
        if(isKeyword(token)) {
            cout << "  Keyword: " << token << endl;
        } else if(isdigit(token[0])) {
            cout << "  Constant: " << token << endl;
        } else {
            cout << "  Identifier: " << token << endl;
        }
    }

    fclose(tokenFile);
    return 0;
}
