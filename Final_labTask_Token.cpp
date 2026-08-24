#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <stack>
#include <bits/stdc++.h>
using namespace std;

int lineNo=0;

int lineNum=0;

char varArray[100][80];
char varTypeArray[100][50];   // stores data type of each variable
int varCount=0;

char library[50][50];
int libraryCount=0;

char intArray[100][50];
int intCount=0;

char operatorArray[20];
int operatorCount=0;

char lineErrors[200][200];
int lineErrorCount = 0;

char commentMsgs[200][200];
int commentCount=0;
// PARENTHESIS STACK (added)
stack<char> parenStack;
bool parenMismatch=false;
bool inStringLiteral=false;
bool isDelimiter(char ch)
{
	if (ch == ' ' || ch == '+' || ch == '-' || ch == '*' ||
		ch == '/' || ch == ',' || ch == ';' || ch == '>' ||
		ch == '<' || ch == '=' || ch == '(' || ch == ')' ||
		ch == '[' || ch == ']' || ch == '{' || ch == '}' || ch == '#')
		return (true);
	return (false);
}

// Returns 'true' if the character is an OPERATOR.
bool isOperator(char ch)
{
	if (ch == '+' || ch == '-' || ch == '*' ||
		ch == '/' || ch == '>' || ch == '<' ||
		ch == '%' || ch == '=')
		return (true);
	return (false);
}
//
bool isPreProcessor(char ch){

	if(ch=='#')
		return true;
	return false;
}
// Returns 'true' if the string is a VALID IDENTIFIER.
bool validIdentifier(char* str)
{
	if (str[0] == '0' || str[0] == '1' || str[0] == '2' ||
		str[0] == '3' || str[0] == '4' || str[0] == '5' ||
		str[0] == '6' || str[0] == '7' || str[0] == '8' ||
		str[0] == '9' || isDelimiter(str[0]) == true)
		return (false);
	return (true);
}

// Returns 'true' if the string is a KEYWORD.
bool isKeyword(char* str)
{
	if (!strcmp(str, "if") || !strcmp(str, "else") || !strcmp(str, "while") || !strcmp(str, "do") ||
		!strcmp(str, "break") || !strcmp(str, "for") || !strcmp(str, "continue") || !strcmp(str, "include") ||
        !strcmp(str, "endl") || !strcmp(str, "return") || !strcmp(str, "case") || !strcmp(str, "sizeof") ||
        !strcmp(str, "typedef") || !strcmp(str, "switch") || !strcmp(str, "unsigned") || !strcmp(str, "void") ||
        !strcmp(str, "static") || !strcmp(str, "using") || !strcmp(str, "namespace") || !strcmp(str, "std") ||
        !strcmp(str, "cout") || !strcmp(str, "struct") || !strcmp(str, "goto") || !strcmp(str, "iostream")||
         !strcmp(str, "include")|| !strcmp(str, "main")|| !strcmp(str, "cin")|| !strcmp(str, "string")||
        !strcmp(str, "float")|| !strcmp(str, "int")|| !strcmp(str, "short")|| !strcmp(str, "long")||
        !strcmp(str, "double"))
		return true;
	return false;
}

bool isDataType(char *str){
    if (!strcmp(str, "int") || !strcmp(str, "float") || !strcmp(str, "double") || !strcmp(str, "long") ||
		!strcmp(str, "short") || !strcmp(str, "char") || !strcmp(str, "bool") || !strcmp(str, "string") )
		return (true);
	return (false);
}

// Returns 'true' if the string is an INTEGER.
bool isInteger(char* str){
	int i, len = strlen(str);

	if (len == 0)
		return (false);
	for (i = 0; i < len; i++) {
		if ((str[i] != '0' && str[i] != '1' && str[i] != '2'
			&& str[i] != '3' && str[i] != '4' && str[i] != '5'
			&& str[i] != '6' && str[i] != '7' && str[i] != '8'
			&& str[i] != '9') ||(str[i] == '-' && i >  0))
			return (false);
	}
	return (true);
}

// Returns 'true' if the string is a REAL NUMBER.
bool isRealNumber(char* str)
{
	int i, len = strlen(str);
	bool hasDecimal = false;

	if (len == 0)
		return (false);
	for (i = 0; i < len; i++) {
		if (str[i] != '0' && str[i] != '1' && str[i] != '2'
			&& str[i] != '3' && str[i] != '4' && str[i] != '5'
			&& str[i] != '6' && str[i] != '7' && str[i] != '8'
			&& str[i] != '9' && str[i] != '.' ||
			(str[i] == '-' && i > 0))
			return (false);
		if (str[i] == '.')
			hasDecimal = true;
	}
	return (hasDecimal);
}

// Extracts the SUBSTRING.
char* subString(char* str, int left, int right)
{
	int i;
	char* subStr = (char*)malloc(
				sizeof(char) * (right - left + 2));

	for (i = left; i <= right; i++)
		subStr[i - left] = str[i];
	subStr[right - left + 1] = '\0';
	return (subStr);
}
//age theke ache kina check kore
bool isUniqueVariable(char* name)
{
	for (int i = 0; i < varCount; i++) {
		if (strcmp(varArray[i], name) == 0)
			return false;
	}
	return true;
}

bool isProperIdentifierShape(char* name)
{
	int len = strlen(name);
	if (len == 0) return false;
	if (!isalpha((unsigned char)name[0]) && name[0] != '_') return false;
	for (int i = 1; i < len; i++) {
		if (!isalnum((unsigned char)name[i]) && name[i] != '_') return false;
	}
	return true;
}
void addVariable(char* name, char* type)
{
    if (strlen(name) == 0 || isKeyword(name) ||
        !isProperIdentifierShape(name) || varCount >= 100)
        return;

    if (isUniqueVariable(name)) {
        strcpy(varArray[varCount], name);
        strcpy(varTypeArray[varCount], type);
        varCount++;
    }
}
bool isUniqueInteger(char* val)
{
	for (int i = 0; i < intCount; i++) {
		if (strcmp(intArray[i], val) == 0)
			return false;
	}
	return true;
}

bool isStorableOperator(char c)
{
	if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%')
		return true;
	return false;
}
void addInteger(char* val)
{
	if (strlen(val) == 0) return;
	if (intCount >= 100) return;
	if (isUniqueInteger(val) == true) {
		strcpy(intArray[intCount], val);
		intCount++;
	}
}
bool isUniqueOperator(char c)
{
	for (int i = 0; i < operatorCount; i++) {
		if (operatorArray[i] == c)
			return false;
	}
	return true;
}
void addOperator(char c)
{
	if (isStorableOperator(c) == false) return;
	if (operatorCount >= 20) return;
	if (isUniqueOperator(c) == true) {
		operatorArray[operatorCount] = c;
		operatorCount++;
	}
}
// ---- library storage helpers ----
bool isUniqueLibrary(char* name)
{
	for (int i = 0; i < libraryCount; i++) {
		if (strcmp(library[i], name) == 0)
			return false;
	}
	return true;
}
void addLibrary(char* name)
{
	if (strlen(name) == 0) return;
	if (libraryCount >= 20) return;
	if (isUniqueLibrary(name) == true) {
		strcpy(library[libraryCount], name);
		libraryCount++;
	}
}
void checkLibrary(char* line)
{
	char* incPos = strstr(line, "include");
	if (incPos == NULL) return;

	char* ltPos = strchr(incPos, '<');
	if (ltPos == NULL) return;
	char* gtPos = strchr(ltPos, '>');
	if (gtPos == NULL) return;

	int left = (int)(ltPos - line) + 1;
	int right = (int)(gtPos - line) - 1;
	if (right < left) return;

	char* libName = subString(line, left, right);
	addLibrary(libName);
	free(libName);
}
void addLineError(char* msg)
{
	if (lineErrorCount >= 200) return;
	strcpy(lineErrors[lineErrorCount], msg);
	lineErrorCount++;
}
void addComment(char* msg)
{
	if (commentCount >= 100) return;
	strcpy(commentMsgs[commentCount], msg);
	commentCount++;
}

// If the line (ignoring leading spaces) starts with "//", record a comment.
void checkComment(char* line)
{
    while (*line == ' ' || *line == '\t')
        line++;

    if (line[0] == '/' && line[1] == '/')
    {
        char msg[100];
        sprintf(msg, "Comment in line - %d", lineNum);
        addComment(msg);
    }
}


void checkSemicolon(char* line)
{
	int len = strlen(line);

	int end = len - 1;
	while (end >= 0 && (line[end] == ' ' || line[end] == '\t' ||
						 line[end] == '\r' || line[end] == '\n'))
		end--;
	if (end < 0) return; // blank line

	int start = 0;
	while (start < len && (line[start] == ' ' || line[start] == '\t'))
		start++;
	if (start >= len) return;

	if (line[start] == '#') return;
	if (start < len - 1 && line[start] == '/' && line[start + 1] == '/') return;
	if (strstr(line, "include") != NULL) return;

	char lastCh = line[end];
	if (lastCh == '{' || lastCh == '}' || lastCh == ')') return;

	if (lastCh != ';') {
		char msg[100];
		sprintf(msg, "';' missing in line - %d", lineNum);
		addLineError(msg);
	}
}

void checkParenthesis(char* line)
{
	int len = strlen(line);

	int start = 0;
	while (start < len && (line[start] == ' ' || line[start] == '\t'))
		start++;
	if (start < len - 1 && line[start] == '/' && line[start + 1] == '/')
		return; // skip comment lines

	for (int i = 0; i < len; i++) {
		char c = line[i];
		if (c == '"') {
			inStringLiteral = !inStringLiteral;
			continue;
		}
		if (inStringLiteral) continue;

		if (c == '(' || c == '{' || c == '[') {
			parenStack.push(c);
		}
		else if (c == ')' || c == '}' || c == ']') {
			if (parenStack.empty()) {
				parenMismatch = true;
			}
			else {
				char top = parenStack.top();
				parenStack.pop();
				bool matches = (c == ')' && top == '(') ||
								(c == '}' && top == '{') ||
								(c == ']' && top == '[');
				if (!matches) parenMismatch = true;
			}
		}
	}
}
void tokenizeLine(char* line, char token[][50], int &tokenCount)
{
    tokenCount = 0;

    int i = 0;

    while (line[i] != '\0' && tokenCount < 100)
    {
        if (line[i] == ' ' || line[i] == '\t')
        {
            i++;
            continue;
        }

        if (line[i] == '#')
        {
            i++;
            continue;
        }

        if (isDelimiter(line[i]))
        {
            token[tokenCount][0] = line[i];
            token[tokenCount][1] = '\0';
            tokenCount++;
            i++;
        }
        else
        {
            int j = 0;

            while (line[i] != '\0' &&
                   !isDelimiter(line[i]) &&
                   line[i] != ' ' &&
                   j < 49)
            {
                token[tokenCount][j] = line[i];
                i++;
                j++;
            }

            token[tokenCount][j] = '\0';
            tokenCount++;
        }
    }
}

void checkExpression(char token[][50], int tokenCount)
{
    if (tokenCount < 2 || strcmp(token[1], "=") != 0)
        return;

    bool valid = true;

    // Check left side
    if (!validIdentifier(token[0]))
        valid = false;

    // Check right side
    for (int i = 2; i < tokenCount && strcmp(token[i], ";") != 0; i++)
    {
        int position = i - 2;

        if (position % 2 == 0)
        {
            // Operand: variable or integer
            if ((!validIdentifier(token[i]) || isKeyword(token[i])) &&
                !isInteger(token[i]))
            {
                valid = false;
                break;
            }
        }
        else
        {
            // Operator
            if (strlen(token[i]) != 1 || !isOperator(token[i][0]))
            {
                valid = false;
                break;
            }
        }
    }

    if (!valid)
    {
        char msg[100];
        sprintf(msg, "Invalid expression in line - %d", lineNum);
        addLineError(msg);
    }
}
bool isCommentLine(char* line)
{
	int i = 0;
	int len = strlen(line);
	while (i < len && (line[i] == ' ' || line[i] == '\t')) i++;
	if (i < len - 1 && line[i] == '/' && line[i + 1] == '/') return true;
	return false;
}

void stripStringLiterals(char* line)
{
	int len = strlen(line);
	bool inStr = false;
	for (int i = 0; i < len; i++) {
		if (line[i] == '"') {
			inStr = !inStr;
			line[i] = ' ';
		}
		else if (inStr) {
			line[i] = ' ';
		}
	}
}

// Parsing the input STRING.
void parse(char* str)
{
    int len = strlen(str);
    int start = 0;

    for (int i = 0; i <= len; i++)
    {
        if (i == len || isDelimiter(str[i]))
        {
            if (start < i)
            {
                char* word = subString(str, start, i - 1);

                if (isKeyword(word))
                {
                    // Keyword
                }
                else if (isInteger(word))
                {
                    addInteger(word);
                }
                else if (isRealNumber(word))
                {
                    // Real number
                }
                else if (validIdentifier(word))
                {
                    // Identifier is handled by checkVariables()
                }
                else
                {
                    char msg[100];
                    sprintf(msg, "Invalid variable - %s", word);
                    addLineError(msg);
                }

                free(word);
            }

            // Store operator
            if (i < len && isOperator(str[i]))
                addOperator(str[i]);

            start = i + 1;
        }
    }
}
void checkVariables(char token[][50], int tokenCount){
    static char undeclared[100][50];
    static int undeclaredCount = 0;

    for (int i = 0; i < tokenCount; i++){
        // Ignore invalid names and keywords
        if (!isProperIdentifierShape(token[i]) || isKeyword(token[i]))
            continue;

        // Ignore function names
        if (i + 1 < tokenCount && strcmp(token[i + 1], "(") == 0)
            continue;

        // Check if variable already exists
        bool declared = false;

        for (int j = 0; j < varCount; j++)
        {
            if (strcmp(varArray[j], token[i]) == 0)
            {
                declared = true;
                break;
            }
        }

        if (declared)
            continue;

        // Check for declaration and find data type
        char dataType[20] = "unknown";
        bool declaration = false;

        for (int j = i - 1; j >= 0; j--)
        {
            if (strcmp(token[j], ";") == 0)
                break;

            if (strcmp(token[j], "int") == 0 ||
                strcmp(token[j], "float") == 0 ||
                strcmp(token[j], "double") == 0 ||
                strcmp(token[j], "char") == 0 ||
                strcmp(token[j], "string") == 0 ||
                strcmp(token[j], "long") == 0 ||
                strcmp(token[j], "short") == 0)
            {
                strcpy(dataType, token[j]);
                declaration = true;
                break;
            }
        }

        if (declaration)
        {
            addVariable(token[i], dataType);
        }
        else
        {
            bool printed = false;

            for (int j = 0; j < undeclaredCount; j++)
            {
                if (strcmp(undeclared[j], token[i]) == 0)
                {
                    printed = true;
                    break;
                }
            }

            if (!printed)
            {
                cout << token[i] << " is not declared" << endl;

                if (undeclaredCount < 100)
                {
                    strcpy(undeclared[undeclaredCount], token[i]);
                    undeclaredCount++;
                }
            }
        }
    }
}
void printFinalOutput(){
for(int i=0;i<lineErrorCount;i++)
		cout<<lineErrors[i]<<endl;
	if (!parenStack.empty() || parenMismatch)
		cout<<"Missing parenthesis."<<endl;

	for(int i=0;i<intCount;i++)
		cout<<"' "<<intArray[i]<<"' is an integer"<<endl;

	for(int i=0;i<commentCount;i++)
		cout << commentMsgs[i] << endl;

	for(int  i=0;i<libraryCount;i++)
		cout<<"Library-"<<(i+1)<<": "<< library[i]<<endl;

    for(int i = 0; i < varCount; i++)
		cout<<"Variable-"<<(i + 1)<<": "<<varArray[i]<<endl;
	   cout<<"Total number of the variables: " <<varCount<<endl;
 for(int i=0;i<operatorCount;i++){
  cout<<"Operator -"<<(i+1)<<": "<<operatorArray[i]<<endl;
}
 cout<<"Total number of the operators: "<<operatorCount<<endl;

}
int main(){

	ifstream MyReadFile("program.cpp");
	string line;
    while(getline(MyReadFile, line)){
        lineNum++; // added: track current line number
        int n = line.length();
        char str[n + 1]; // copying the contents of the string to char array
        strcpy(str, line.c_str());
        checkLibrary(str);
        checkComment(str);
        checkSemicolon(str);
        checkParenthesis(str); // handles quoted text internally

        if (!isCommentLine(str)) {
            char codeOnly[n + 1];
            strcpy(codeOnly, str);
            stripStringLiterals(codeOnly); // blank out "..." contents

            char token[100][50];
            int tokenCount = 0;
            tokenizeLine(codeOnly, token, tokenCount);
            checkExpression(token, tokenCount);
            checkVariables(token, tokenCount);
            parse(codeOnly);
        }
    }
    MyReadFile.close();
	printFinalOutput();
	return (0);
}
