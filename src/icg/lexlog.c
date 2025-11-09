#include "lexlog.h"
#include "minic.tab.h"
#include <string.h>

// Global lexical output file pointer
FILE* lexFile = NULL;

/* Token category mapping for .lex output.
 * getTokenCategory() maps MiniC tokens to one of: KEYWORD, LITERAL,
 * IDENTIFIER, OPERATOR, or PUNCTUATOR.  Keep this concise to avoid
 * a large block comment in the source (documentation belongs in README).
 */

// Map token to generalized category
const char* getTokenCategory(int token) {
    switch(token) {
        // ============================================================
        // KEYWORD - All reserved words and keyword-like tokens
        // ============================================================
        
        // Type specifiers
        case tint:         // int
        case tfloat:       // float
        case tchar:        // char
        case tvoid:        // void
        case tbool:        // bool
        case tstring:      // string
        // Note: long, short, signed, unsigned not in current scanner but mapped here
        
        // Storage class and type qualifiers
        case tconst:       // const
        // Note: volatile, typedef, static, extern, register not in scanner
        
        // Aggregate types
        case tstruct:      // struct
        // Note: union, enum not in current scanner
        
        // Control flow keywords
        case tif:          // if
        case telse:        // else
        case twhile:       // while
        case tfor:         // for
        case tswitch:      // switch
        case tcase:        // case
        case tdefault:     // default
        case tbreak:       // break
        case tcontinue:    // continue
        case treturn:      // return
        // Note: do, goto not in scanner
        
        // Boolean literals (treated as keywords in MiniC)
        case ttrue:        // true
        case tfalse:       // false
            return "KEYWORD";
        
        // ============================================================
        // LITERAL - All constant values
        // ============================================================
        case tnumber:          // Integer literals (123, 0x1A, 0755)
        case tfloatnumber:     // Float literals (3.14, 1.0e-5)
        case tchar_literal:    // Character literals ('A', '\n')
        case tstring_literal:  // String literals ("hello")
            return "LITERAL";
        
        // ============================================================
        // IDENTIFIER - User-defined names
        // ============================================================
        case tident:           // Variables, functions, struct tags
            return "IDENTIFIER";
        
        // ============================================================
        // OPERATOR - All operators (arithmetic, logical, bitwise, assignment, access)
        // ============================================================
        
        // Comparison operators
        case tequal:       // ==
        case tnotequ:      // !=
        case tlesse:       // <=
        case tgreate:      // >=
        
        // Logical operators
        case tand:         // &&
        case tor:          // ||
        
        // Member access
        case tarrow:       // -> (arrow operator for pointer member access)
        
        // Increment/Decrement
        case tinc:         // ++
        case tdec:         // --
        
        // Compound assignment operators
        case taddAssign:   // +=
        case tsubAssign:   // -=
        case tmulAssign:   // *=
        case tdivAssign:   // /=
        case tmodAssign:   // %=
        
        // Single-character operators
        case '+':          // Addition
        case '-':          // Subtraction / Unary minus
        case '*':          // Multiplication / Dereference
        case '/':          // Division
        case '%':          // Modulo
        case '<':          // Less than
        case '>':          // Greater than
        case '=':          // Assignment
        case '!':          // Logical NOT
        case '&':          // Bitwise AND / Address-of
        case '|':          // Bitwise OR
        case '^':          // Bitwise XOR
        case '~':          // Bitwise NOT
            return "OPERATOR";
        
        // ============================================================
        // PUNCTUATOR - Separators and delimiters
        // ============================================================
        case '(':          // Left parenthesis
        case ')':          // Right parenthesis
        case '{':          // Left brace
        case '}':          // Right brace
        case '[':          // Left bracket
        case ']':          // Right bracket
        case ';':          // Semicolon
        case ',':          // Comma
        case '.':          // Dot (struct member access)
        case ':':          // Colon
        case '?':          // Question mark (ternary operator - punctuator part)
            return "PUNCTUATOR";
        
        // ============================================================
        // FALLBACK - Unknown tokens default to PUNCTUATOR
        // ============================================================
        default:
            return "PUNCTUATOR";
    }
}

// Log a token to the .lex file with generalized category
void logToken(int token, const char* lexeme) {
    if (lexFile != NULL) {
        const char* category = getTokenCategory(token);
        fprintf(lexFile, "Category: %-12s  Lexeme: %s\n", category, lexeme);
    }
}
