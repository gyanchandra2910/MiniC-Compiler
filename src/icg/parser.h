#ifndef _PARSER_
#define _PARSER_

struct tokenType {
	int number;
	char *value;
};

typedef struct nodeType {
	struct tokenType token;
	enum {terminal, nonterm} noderep;
	struct nodeType *son;
	struct	nodeType *brother;
}Node;

enum nodeNumber {
		ACTUAL_PARAM,	ADD,			ADD_ASSIGN,		ARRAY_VAR,		ASSIGN_OP,
		BREAK_ST,		CALL,			CASE_EXP,		CASE_LST,		CASE_ST,		
		COMPOUND_ST,	CONST_TYPE,		CONTINUE_ST,	DCL,			DCL_ITEM,		
		DCL_LIST,		DCL_SPEC,		DEFAULT_ST,		DIV,			DIV_ASSIGN,		
		EQ,				ERROR,			EXP_ST,			FORMAL_PARA,	FOR_DCL,		
		FOR_EXP,		FOR_INC,		FOR_ST,			FUNC_DEF,		FUNC_HEAD,		
		GE,				GT,				IDENT,			IF_ELSE_ST,		IF_ST,			
		INDEX,			INT_TYPE,		LE,				LOGICAL_AND,	LOGICAL_NOT,	
	LOGICAL_OR,		LT,				MOD_ASSIGN,		MUL,			MUL_ASSIGN,		
	NE,				NUMBER,			PARAM_DCL,		POST_DEC,		POST_INC,		
	PRE_DEC,		PRE_INC,		PROGRAM,		REMAINDER,      MOD,    		
    RETURN_ST,		SIMPLE_VAR,		STAT_LIST,		SUB,			SUB_ASSIGN,		
    SWITCH_ST,		UNARY_MINUS,	VOID_TYPE,		WHILE_ST,
    FLOAT_TYPE,		CHAR_TYPE,		STRING_TYPE,	BOOL_TYPE,		FLOAT_NUMBER,	
    CHAR_LITERAL,	STRING_LITERAL,	BOOL_LITERAL,	STRUCT_TYPE,	STRUCT_DCL,
    STRUCT_VAR,		DOT_ACCESS,		ARROW_ACCESS,	ADDRESS_OF,		DEREFERENCE,
    POINTER_TYPE,	POINTER_VAR
};char* toString(char* string);

Node* buildNode(int tokenNumber, char* tokenValue);
Node* buildTree(int tokenNumber, Node* son);
void appendNext(Node* node, Node* next);
void printNode(Node *pt, int indent, FILE* astFile);
void printTree(Node *ptr, int indent, FILE* astFile);
void yyerror(char *msg);

Node* parse(FILE *mcFile);

#endif