#ifndef LEXLOG_H
#define LEXLOG_H

#include <stdio.h>

// Global lexical output file
extern FILE* lexFile;

// Function to get token name from token number
const char* getTokenName(int token);

// Function to log a token
void logToken(int token, const char* lexeme);

#endif // LEXLOG_H
