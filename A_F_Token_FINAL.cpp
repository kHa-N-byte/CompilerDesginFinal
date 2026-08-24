#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <stack>
#include <bits/stdc++.h>
using namespace std;

int lineNum = 0;

char variableArray[100][50];
char variableTypeArray[100][20];   // stores data type of each variable
int variableCount = 0;

char library[20][50];
int libraryCount = 0;

char integerArray[100][20];
int integerCount = 0;

char operatorArray[20];
int operatorCount = 0;

char lineErrors[200][100];
int lineErrorCount = 0;

char commentMsgs[100][100];
int commentCount = 0;

// PARENTHESIS STACK (added)
stack<char> parenStack;
bool parenMismatch = false;
bool inStringLiteral = false;

bool isDelimiter(char ch)
{
	if (ch == ' ' || ch == '+' || ch == '-' || ch == '*' ||
		ch == '/' || ch == ',' || ch == ';' || ch == '>' ||
		ch == '<' || ch == '=' || ch == '(' || ch == ')' ||
		ch == '[' || ch == ']' || ch == '{' || ch == '}' || ch == '#')
		return (true);
	return (false);
}

bool isOperator(char ch)
{
	if (ch == '+' || ch == '-' || ch == '*' ||
		ch == '/' || ch == '>' || ch == '<' ||
		ch == '%' || ch == '='  )
		return (true);
	return (false);
}
bool isPreProcessor(char ch)
{
	if (ch == '#'  )
		return (true);
	return (false);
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

bool isKeyword(char* str)
{
	if (!strcmp(str, "if") || !strcmp(str, "else") ||
		!strcmp(str, "while") || !strcmp(str, "do") ||
		!strcmp(str, "break") || !strcmp(str, "for") ||
		!strcmp(str, "continue") || !strcmp(str, "int")
		|| !strcmp(str, "double") || !strcmp(str, "float")
		|| !strcmp(str, "return") || !strcmp(str, "char")
		|| !strcmp(str, "case") || !strcmp(str, "char")
		|| !strcmp(str, "sizeof") || !strcmp(str, "long")
		|| !strcmp(str, "short") || !strcmp(str, "typedef")
		|| !strcmp(str, "switch") || !strcmp(str, "unsigned")
		|| !strcmp(str, "void") || !strcmp(str, "static")
		|| !strcmp(str, "struct") || !strcmp(str, "goto")
        || !strcmp(str, "include")|| !strcmp(str, "iostream")
        || !strcmp(str, "using") || !strcmp(str, "namespace")
        || !strcmp(str, "std") || !strcmp(str, "main")
        || !strcmp(str, "cout") || !strcmp(str, "cin")
        || !strcmp(str, "endl") || !strcmp(str, "string") )
		return true;
	return false;
}


bool isInteger(char* str)
{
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

bool isUniqueVariable(char* name)    //age theke ache kina check kore
{
	for (int i = 0; i < variableCount; i++) {
		if (strcmp(variableArray[i], name) == 0)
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


void addVariable(char* name)
{
	if (strlen(name) == 0) return;
	if (isKeyword(name) == true) return;
	if (isProperIdentifierShape(name) == false) return;
	if (variableCount >= 100) return;
	if (isUniqueVariable(name) == true) {
		strcpy(variableArray[variableCount], name);
		variableCount++;
	}
}

bool isUniqueInteger(char* val)
{
	for (int i = 0; i < integerCount; i++) {
		if (strcmp(integerArray[i], val) == 0)
			return false;
	}
	return true;
}

void addInteger(char* val)
{
	if (strlen(val) == 0) return;
	if (integerCount >= 100) return;
	if (isUniqueInteger(val) == true) {
		strcpy(integerArray[integerCount], val);
		integerCount++;
	}
}

bool isStorableOperator(char c)
{
	if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%')
		return true;
	return false;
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
	int i = 0;
	int len = strlen(line);
	while (i < len && (line[i] == ' ' || line[i] == '\t')) i++;
	if (i < len - 1 && line[i] == '/' && line[i + 1] == '/')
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
	int len = strlen(line);
	int i = 0;

	while (i < len && tokenCount < 100) {
		char c = line[i];
		if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
			i++;
			continue;
		}
		if (c == '#') { i++; continue; } // preprocessor hash not tokenized
		if (isDelimiter(c))
            {
			token[tokenCount][0] = c;
			token[tokenCount][1] = '\0';
			tokenCount++;
			i++;
		    }
		else {
			int j = i;
			while (j < len && !isDelimiter(line[j]) && line[j] != ' ')
				j++;
			int L = j - i;
			if (L >= 50) L = 49;
			strncpy(token[tokenCount], line + i, L);
			token[tokenCount][L] = '\0';
			tokenCount++;
			i = j;
		}
	}
}

void checkExpression(char token[][50], int tokenCount)
{
	if (tokenCount < 2) return;
	if (strcmp(token[1], "=") != 0) return;

	bool valid = true;

	if (validIdentifier(token[0]) == false) valid = false;

	int semiIdx = -1;
	for (int i = 2; i < tokenCount; i++) {
		if (strcmp(token[i], ";") == 0) { semiIdx = i; break; }
	}
	int endIdx = (semiIdx == -1) ? tokenCount : semiIdx;
	int rhsCount = endIdx - 2;

	if (rhsCount <= 0 || rhsCount % 2 == 0) {
		valid = false;
	}
	else {
		for (int i = 2; i < endIdx; i++) {
			int pos = i - 2;
			if (pos % 2 == 0) {
				bool isVar = (validIdentifier(token[i]) == true &&
							  isKeyword(token[i]) == false);
				bool isInt = isInteger(token[i]);
				if (!isVar && !isInt) { valid = false; break; }
			}
			else {
				// must be a valid operator
				if (strlen(token[i]) != 1 || isOperator(token[i][0]) == false) {
					valid = false;
					break;
				}
			}
		}
	}

	if (!valid) {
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


void parse(char* str)
{
	int left = 0, right = 0;
	int len = strlen(str);

	while (right <= len && left <= right) {
		if (isDelimiter(str[right]) == false){
                right++;
		}

		if (isDelimiter(str[right]) == true && left == right) {
			if (isOperator(str[right]) == true)
				//printf("'%c' IS AN OPERATOR\n", str[right]);
				// added: keep track of unique operators
				addOperator(str[right]);
				//opCount++

            //check parenthesis
            if (isPreProcessor(str[right]) == true);
				//printf("'%c' IS A PreProcessor\n", str[right]);
				 // library extraction is handled separately by checkLibrary()
			right++;
			left = right;

		}

		  else if (isDelimiter(str[right]) == true && left != right
                   || (right == len && left != right)) {

                char* subStr = subString(str, left, right - 1);
                //delimeter " "||"<"
                //isPreprocessor(subStr == true){
                // already exists - none
                //doesn't exist = preArray[preProcessorcount]=subStr
                //preProcessorcount++

                //}

                if (isKeyword(subStr) == true){
                   // printf("'%s' IS A KEYWORD\n", subStr);
                   // keywords are not stored as variables/integers
                }
                else if (isInteger(subStr) == true){
                   // printf("'%s' IS AN INTEGER\n", subStr);
                   // added: keep track of unique integers
                   addInteger(subStr);
                }
                else if (isRealNumber(subStr) == true){
                   // printf("'%s' IS A REAL NUMBER\n", subStr);
                }
                else if (validIdentifier(subStr) == true){
					//&& isDelimiter(str[right - 1]) == false)
                   // printf("'%s' IS A VALID IDENTIFIER\n", subStr);
                        // already exists - none
                        //doesn't exist = idArray[idCount]=subStr
                        //idCount++
                        // added: keep track of unique variables
                        addVariable(subStr);
                }
                else if (validIdentifier(subStr) == false){
                   // printf("'%s' IS NOT A VALID IDENTIFIER\n", subStr);
                   // added: report invalid variable name
                   //cout<<"Invalid variable -"<<subStr<<endl;
                   char msg[100];
                   sprintf(msg, "Invalid variable - %s", subStr);
                   addLineError(msg);
                }

			left = right;
			free(subStr); // added: avoid leaking the malloc'd substring
		}
	}
	return;
}

void checkVariables(char token[][50], int tokenCount)
{
    static char undeclared[100][50];
    static int undeclaredCount = 0;

    for (int i = 0; i < tokenCount; i++)
    {
        // Only proper identifiers
        if (!isProperIdentifierShape(token[i]))
            continue;

        // Keywords are ignored
        if (isKeyword(token[i]))
            continue;

        // If next token is '(' then it is a function
        if (i + 1 < tokenCount &&
            strcmp(token[i + 1], "(") == 0)
        {
            continue;
        }

        // Check whether variable is already declared
        bool declared = false;

        for (int j = 0; j < variableCount; j++)
        {
            if (strcmp(variableArray[j], token[i]) == 0)
            {
                declared = true;
                break;
            }
        }

        if (declared)
            continue;

        // Check whether this line declares the variable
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
                declaration = true;
                break;
            }
        }

        if (declaration)
        {
            addVariable(token[i]);
        }
        else
        {
            // Print only once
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

                strcpy(undeclared[undeclaredCount], token[i]);
                undeclaredCount++;
            }
        }
    }
}
void printFinalOutput()
{
for(int i=0;i<lineErrorCount;i++)
		cout<<lineErrors[i]<<endl;
	if (!parenStack.empty() || parenMismatch)
		cout<<"Missing parenthesis."<<endl;

	for(int i=0;i<integerCount;i++)
		cout<<"' "<<integerArray[i]<<"' is an integer"<<endl;

	for(int i=0;i<commentCount;i++)
		cout << commentMsgs[i] << endl;

	for(int  i=0;i<libraryCount;i++)
		cout<<"Library-"<<(i+1)<<": "<< library[i]<<endl;

    for(int i = 0; i < variableCount; i++)
		cout<<"Variable-"<<(i + 1)<<": "<<variableArray[i]<<endl;
	   cout<<"Total number of the variables: " <<variableCount<<endl;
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
        //cout<<line<<endl;
        int n = line.length();    char str[n + 1]; // copying the contents of the string to char array
        strcpy(str, line.c_str());
        //char str[100] = "int ab = bcd + 1c + 2.5 - 10;";
        //cout<<str<<endl;

        // added: checks required by the assignment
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
	// calling the parse function

	// added: print everything only after the whole file has been scanned
	printFinalOutput();

	return (0);
}
