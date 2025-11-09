#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "icg.h"

int lvalue;
int returnFlag;
int assignFlag;
FILE * file;

SymbolTable* currentTable;
FlowTable* flowTable;
StructTypeTable* globalStructTable;

/* Emit a single opcode with no operands to the ucode file. */
void emit0(char *opcode){
	fprintf(file, "           %s\n", opcode);
}

/* Emit an opcode with one integer operand. */
void emit1(char *opcode, int operand) {
	fprintf(file, "           %-7s %d\n", opcode, operand);
}

/* Emit an opcode with two integer operands. */
void emit2(char *opcode, int operand1, int operand2) {
	fprintf(file, "           %-7s %-7d %d\n", opcode, operand1, operand2);
}

/* Emit a jump opcode that takes a label operand. */
void emitJump(char *opcode, char *operand) {
	fprintf(file, "           %-7s %s\n", opcode, operand);
}

/* Emit a symbol-related opcode with base/offset/size fields. */
void emitSym(char *opcode, int base, int offset, int size) {
	fprintf(file, "           %-7s %-7d %-7d %d\n", opcode, base, offset, size);
}

/* Emit a procedure header line for a function with its attributes. */
void emitProc(char *label, int proc1, int proc2, int proc3) {
	fprintf(file, "%-10s %-7s %-7d %-7d %d\n", label, "proc", proc1, proc2, proc3);
}

/* Emit an opcode with a floating-point operand. */
void emitFloat(char *opcode, double value) {
	fprintf(file, "           %-7s %.10g\n", opcode, value);
}

/* Emit an opcode with a string operand. */
void emitString(char *opcode, char *str) {
	fprintf(file, "           %-7s %s\n", opcode, str);
}

/* Emit a label followed by a nop (used as label placeholder). */
void emitLabel(char *label) {
	fprintf(file, "%-10s nop\n", label);
}


/* Emit code to load a value represented by AST node `ptr`.
 * Supports integer, float, char and string literals and variables.
 */
void rv_emit(SymbolTable *table, Node *ptr) {
	int stIndex;
	SymbolTable *stTable = table;

	if(ptr->token.number == NUMBER)
		emit1("ldc", atoi(ptr->token.value));
	else if(ptr->token.number == BOOL_LITERAL)
		emit1("ldc", atoi(ptr->token.value));
	else if(ptr->token.number == FLOAT_NUMBER) {
		emitFloat("ldf", atof(ptr->token.value));
	}
	else if(ptr->token.number == CHAR_LITERAL) {
		int charVal = ptr->token.value[1];
		if(ptr->token.value[1] == '\\' && ptr->token.value[2]) {
			switch(ptr->token.value[2]) {
				case 'n': charVal = '\n'; break;
				case 't': charVal = '\t'; break;
				case 'r': charVal = '\r'; break;
				case '0': charVal = '\0'; break;
				case '\\': charVal = '\\'; break;
				case '\'': charVal = '\''; break;
				default: charVal = ptr->token.value[2]; break;
			}
		}
		emit1("ldc", charVal);
	}
	else if(ptr->token.number == STRING_LITERAL) {
		emitString("lds", ptr->token.value);
	}
	else {
		lookupSymbol(ptr->token.value, &stTable, &stIndex);

		if(stIndex == -1) return;

		SymbolInfo *found = &(stTable->symbols[stIndex]);
		
		if( found->qual == CONST_QUAL ) {
			if(found->spec == FLOAT_SPEC)
				emitFloat("ldf", found->floatInitValue);
			else
				emit1("ldc", found->initialValue);
		}
		else if( found->spec == FLOAT_SPEC )
			emit2("ldf_var", stTable->base, stTable->symbols[stIndex].offset);
		else if( found->width > 1 ) 
            emit2("lda", stTable->base, stTable->symbols[stIndex].offset);
		else 
            emit2("lod", stTable->base, stTable->symbols[stIndex].offset);
	}
}

/* Process a simple (non-array) variable declaration and insert into symbol table.
 * Handles const initializers, floats, chars and strings.
 */
void processSimpleVariable(SymbolTable *table, Node *ptr, typeSpecifier spec, typeQualifier qual) {
	int sign = 1;

	Node *p = ptr->son;
	Node *q = ptr->brother;

	if(ptr->token.number != SIMPLE_VAR)
		printf("error in SIMPLE_VAR\n");
	
	if(qual == CONST_QUAL){
		if(q == NULL){
			printf("%s must have a constant value\n", ptr->token.value);
			return;
		}

		if(spec == FLOAT_SPEC) {
			double init;
			if(q->token.number == UNARY_MINUS){
				sign = -1;
				q = q->son;
			}
			init = sign * atof(q->token.value);
			int symIdx = insertSymbol(table, qual, spec, p->token.value, 2, 0); // width=2 for float
			if(symIdx == -1 && table->count > 0)
				table->symbols[table->count-1].floatInitValue = init;
		}
		else if(spec == CHAR_SPEC) {
			int init = q->token.value[1];
			if(q->token.value[1] == '\\' && q->token.value[2]) {
				switch(q->token.value[2]) {
					case 'n': init = '\n'; break;
					case 't': init = '\t'; break;
					case 'r': init = '\r'; break;
					case '0': init = '\0'; break;
					case '\\': init = '\\'; break;
					case '\'': init = '\''; break;
					default: init = q->token.value[2]; break;
				}
			}
			insertSymbol(table, qual, spec, p->token.value, 0, init);
		}
		else {
			int init;
			if(q->token.number == UNARY_MINUS){
				sign = -1;
				q = q->son;
			}
			init = sign * atoi(q->token.value);
			insertSymbol(table, qual, spec, p->token.value, 0, init);
		}
	}
	else {
		int width = 1;
		if(spec == FLOAT_SPEC) {
			width = 2; // Floats need 2 slots
		}
		else if(spec == STRING_SPEC) {
			// Strings need more space - store length+1 for null terminator
			if(q && q->token.number == STRING_LITERAL) {
				int len = strlen(q->token.value) - 2; // exclude quotes
				width = len + 1;
			} else {
				width = 100; // default string buffer size
			}
		}
		insertSymbol(table, qual, spec, p->token.value, width, 0);
	}
}

/* Process an array variable declaration and insert into symbol table. */
void processArrayVariable(SymbolTable *table, Node *ptr, typeSpecifier spec, typeQualifier qual) {
	Node *p = ptr->son;
	int size;

	if(ptr->token.number != ARRAY_VAR) {
		fprintf(file, "error in ARRAY_VAR\n");
		return;
	}

	if(p->brother == NULL) {
		fprintf(file, "array size must be specified\n");
		return;
	}
	else
		size = atoi(p->brother->token.value);

	insertSymbol(table, qual, spec, p->token.value, size, 0);
}

/* Process a struct type declaration and build a field symbol table. */
void processStructDeclaration(Node *ptr) {
	// ptr is STRUCT_DCL node
	// Structure: STRUCT_DCL -> IDENT (struct name) -> field declarations
	Node *structNameNode = ptr->son;
	if(!structNameNode || structNameNode->token.number != IDENT) {
		fprintf(file, "Struct declaration error: missing struct name\n");
		return;
	}
	
	char *structName = structNameNode->token.value;
	Node *fieldNode = structNameNode->brother;
	
	// Create symbol table for struct fields
	SymbolTable *fieldTable = createSymbolTable(NULL, 0);
	int totalSize = 0;
	
	// Process each field
	while(fieldNode) {
		if(fieldNode->token.number == DCL) {
			Node *typeNode = fieldNode->son;
			Node *identNode = typeNode->brother;
			
			if(!identNode || identNode->token.number != IDENT) {
				fieldNode = fieldNode->brother;
				continue;
			}
			
			typeSpecifier fieldSpec = INT_SPEC;
			int fieldWidth = 1;
			
			// Determine field type
			if(typeNode->token.number == INT_TYPE) {
				fieldSpec = INT_SPEC;
				fieldWidth = 1;
			} else if(typeNode->token.number == FLOAT_TYPE) {
				fieldSpec = FLOAT_SPEC;
				fieldWidth = 2;
			} else if(typeNode->token.number == CHAR_TYPE) {
				fieldSpec = CHAR_SPEC;
				fieldWidth = 1;
			} else if(typeNode->token.number == BOOL_TYPE) {
				fieldSpec = BOOL_SPEC;
				fieldWidth = 1;
			}
			
			// Insert field into field table
			insertSymbol(fieldTable, VAR_QUAL, fieldSpec, identNode->token.value, fieldWidth, 0);
			totalSize += fieldWidth;
		}
		fieldNode = fieldNode->brother;
	}
	
	// Register struct type
	insertStructType(globalStructTable, structName, fieldTable, totalSize);
}

void processDeclaration(SymbolTable *table, Node *ptr) {
	typeSpecifier spec;
	typeQualifier qual;
	Node *p, *q;

	if(ptr->token.number != DCL_SPEC) {
		fprintf(file,"Declaration error!\n");
		return;
	}

	spec = INT_SPEC;
	qual = VAR_QUAL;
	char *structName = NULL;

	p = ptr->son;
	while(p) {
		if(p->token.number == INT_TYPE)
			spec = INT_SPEC;
		else if(p->token.number == FLOAT_TYPE)
			spec = FLOAT_SPEC;
		else if(p->token.number == CHAR_TYPE)
			spec = CHAR_SPEC;
		else if(p->token.number == STRING_TYPE)
			spec = STRING_SPEC;
		else if(p->token.number == BOOL_TYPE)
			spec = BOOL_SPEC;
		else if(p->token.number == STRUCT_TYPE) {
			spec = STRUCT_SPEC;
			if(p->son && p->son->token.number == IDENT)
				structName = p->son->token.value;
		}
		else if(p->token.number == CONST_TYPE)
			qual = CONST_QUAL;
		else {
			fprintf(file, "type Error\n");
			return;
		}
		p = p->brother;
	}
	p = ptr->brother;

	if(p->token.number != DCL_ITEM) {
		fprintf(file, "Declaration error! : DCL_ITEM\n");
		return;
	}

	while(p) {
		q = p->son;
		switch(q->token.number) {
			case POINTER_VAR:
				if(spec == STRUCT_SPEC) {
					// Pointer to struct: struct Point *ptr
					if(!structName) {
						fprintf(file, "Pointer to struct without type name\n");
						break;
					}
					StructTypeDef *structDef = lookupStructType(globalStructTable, structName);
					if(!structDef) {
						fprintf(file, "Unknown struct type: %s\n", structName);
						break;
					}
					Node *varName = q->son;
					int symIdx = insertSymbol(table, qual, POINTER_SPEC, varName->token.value, 1, 0);
					if(symIdx == -1 && table->count > 0) {
						table->symbols[table->count-1].pointerTo = STRUCT_SPEC;
						table->symbols[table->count-1].structName = structName;
						table->symbols[table->count-1].structTable = structDef->fieldTable;
					}
				} else {
					// Pointer to primitive type: int *ptr
					Node *varName = q->son;
					insertSymbol(table, qual, POINTER_SPEC, varName->token.value, 1, 0);
					if(table->count > 0) {
						table->symbols[table->count-1].pointerTo = spec;
					}
				}
				break;
			case SIMPLE_VAR:
				if(spec == STRUCT_SPEC) {
					// Struct variable: need struct name and look up size
					if(!structName) {
						fprintf(file, "Struct variable without type name\n");
						break;
					}
					StructTypeDef *structDef = lookupStructType(globalStructTable, structName);
					if(!structDef) {
						fprintf(file, "Unknown struct type: %s\n", structName);
						break;
					}
					// Store struct info in symbol
					Node *varName = q->son;
					int symIdx = insertSymbol(table, qual, spec, varName->token.value, structDef->size, 0);
					if(symIdx == -1 && table->count > 0) {
						table->symbols[table->count-1].structName = structName;
						table->symbols[table->count-1].structTable = structDef->fieldTable;
					}
				} else {
					processSimpleVariable(table,q,spec,qual);
				}
			    break;
			case ARRAY_VAR:
				processArrayVariable(table,q,spec,qual);
			    break;
			default:
				fprintf(file,"Declaration error! : SIMPLE VAR or ARRAY_VAR\n");
			    break;
		}
		p = p->brother;
	}
}


/* Prepare function-level symbol information for a function declaration (parameters and return type). */
void processFuncHeader(SymbolTable *table, Node *ptr) {
	typeSpecifier returnType;
	int noArguments;
	Node *p;

	if(ptr->son->token.number != FUNC_HEAD) {
		fprintf(file, "error in processFuncHeader\n");
		return;
	}

	p = ptr->son->son->son;
	while (p) {
		if(p->token.number == INT_TYPE)
			returnType = INT_SPEC;
		else if(p->token.number == VOID_TYPE)
			returnType = VOID_SPEC;
		else if(p->token.number == FLOAT_TYPE)
			returnType = FLOAT_SPEC;
		else if(p->token.number == CHAR_TYPE)
			returnType = CHAR_SPEC;
		else if(p->token.number == STRING_TYPE)
			returnType = STRING_SPEC;
		else if(p->token.number == BOOL_TYPE)
			returnType = BOOL_SPEC;
		else {
			fprintf(file, "processFuncHeader error! : returnType\n");
		}
		p = p->brother;
	}
	p = ptr->son->son->brother->brother;
	p = p->son;

	noArguments = 0;

	while(p) {
		noArguments++;
		p = p->brother;
	}
	insertSymbol(table, FUNC_QUAL, returnType, ptr->son->son->brother->token.value,noArguments,0);
}


/* Generate code and symbol table for a function: create local symbol table, emit proc header and body. */
void processFunction(SymbolTable *table, Node *ptr) { 
	Node *p;

	SymbolTable * newTable = createSymbolTable(table, table->base+1);
	//parameter 처리
	if(ptr->son->son->brother->brother->son) {
		for(p = ptr->son->son->brother->brother->son; p; p = p->brother) {
			if(p->token.number == PARAM_DCL)
				processDeclaration(newTable, p->son);
			else {
				fprintf(file,"error! in processfunction\n");
				return;
			}
		}
	}

	for(p = ptr->son->brother->son->son; p ; p = p->brother) {
		if(p->token.number == DCL)
			processDeclaration(newTable, p->son);
		else {
			fprintf(file,"error! in processfunction2\n");
			return;
		}
	}
	emitProc(ptr->son->son->brother->token.value, newTable->offset-1, newTable->base, 2);

	//지역변수 	
	for(int i = 0; i < newTable->count; i++)
		emitSym("sym", newTable->base, newTable->symbols[i].offset, newTable->symbols[i].width);
	
	for(p = ptr->son; p; p = p->brother) {
		if(p->token.number == COMPOUND_ST)
			processStatement(newTable,p);
	}

	if(!returnFlag) emit0("ret");
	emit0("end");

	free(newTable);
}


/* Determine if an expression or any of its operands evaluates to float (used to pick float ops). */
int isFloatExpression(SymbolTable *table, Node *ptr) {
	int stIndex;
	SymbolTable *stTable;
	
	if(ptr == NULL) return 0;
	
	// Check if it's a float literal
	if(ptr->noderep == terminal) {
		if(ptr->token.number == FLOAT_NUMBER) return 1;
		
		// Check if it's a float variable
		if(ptr->token.number == IDENT) {
			stTable = table;
			lookupSymbol(ptr->token.value, &stTable, &stIndex);
			if(stIndex != -1 && stTable->symbols[stIndex].spec == FLOAT_SPEC)
				return 1;
		}
		return 0;
	}
	
	// For operations, check if any operand is float
	if(ptr->son && isFloatExpression(table, ptr->son)) return 1;
	if(ptr->son && ptr->son->brother && isFloatExpression(table, ptr->son->brother)) return 1;
	
	return 0;
}


/* Emit code for operators and handle rvalue/lvalue contexts for complex expressions. */
void processOperator(SymbolTable *table, Node *ptr) {
	int stIndex;
	
	switch(ptr->token.number) {
		case ASSIGN_OP: 
        {
			Node *lhs = ptr->son, *rhs = ptr->son->brother;

			if(lhs->noderep == nonterm) {
				lvalue = 1;
				processOperator(table, lhs);
				lvalue = 0;
			}

			if(rhs->noderep == nonterm) {
				assignFlag = 1;
				processOperator(table, rhs);
				assignFlag = 0;
			}
			else
				rv_emit(table, rhs);

			if(lhs->noderep == terminal) {
				SymbolTable * stTable = table;
				lookupSymbol(lhs->token.value, &stTable, &stIndex);
				if(stIndex == -1) {
					printf("undefined variable: %s\n", lhs->token.value);
					return;
				}
				// Use stf for float variables, str for others
				if(stTable->symbols[stIndex].spec == FLOAT_SPEC)
					emit2("stf", stTable->base, stTable->symbols[stIndex].offset);
				else
					emit2("str", stTable->base, stTable->symbols[stIndex].offset);
			}
			else
				emit0("sti");
			break;
		}
		case ADD_ASSIGN: case SUB_ASSIGN: case MUL_ASSIGN:
		case DIV_ASSIGN: case MOD_ASSIGN: 
        {
			Node *lhs = ptr->son, *rhs = ptr->son->brother;
			int nodeNum = ptr->token.number;
			int isFloat = 0;
			ptr->token.number = ASSIGN_OP;

			if(lhs->noderep == nonterm) {
				lvalue = 1;
				processOperator(table, lhs);
				lvalue = 0;
			}

			ptr->token.number = nodeNum;

			if(lhs->noderep == nonterm)
				processOperator(table, lhs);
			else
				rv_emit(table,lhs);

			if(rhs->noderep == nonterm)
				processOperator(table, rhs);
			else
				rv_emit(table, rhs);

			// Check if we're doing float operations
			isFloat = isFloatExpression(table, lhs) || isFloatExpression(table, rhs);

			switch(ptr->token.number) {
				case ADD_ASSIGN: emit0(isFloat ? "addf" : "add"); break;
				case SUB_ASSIGN: emit0(isFloat ? "subf" : "sub"); break;
				case MUL_ASSIGN: emit0(isFloat ? "multf" : "mult"); break;
				case DIV_ASSIGN: emit0(isFloat ? "divf" : "div"); break;
				case MOD_ASSIGN: emit0("mod"); break;
			}

			if(lhs->noderep == terminal) {
				SymbolTable * findTable = table;
				lookupSymbol(lhs->token.value, &findTable, &stIndex);
				if(stIndex == -1) {
					printf("undefined variable: %s\n", lhs->token.value);
					return;
				}
				// Use stf for float variables, str for others
				if(findTable->symbols[stIndex].spec == FLOAT_SPEC)
					emit2("stf", findTable->base, findTable->symbols[stIndex].offset);
				else
					emit2("str", findTable->base, findTable->symbols[stIndex].offset);
			}
			else
				emit0("sti");
			break;
		}

		case ADD:	case SUB:	case MUL:	case DIV:	case REMAINDER:
		case EQ:	case NE:	case GT:	case LT:	case GE:
		case LE:	case LOGICAL_AND: case LOGICAL_OR:
		{
			Node *lhs = ptr->son, *rhs = ptr->son->brother;
			int isFloat = 0;

			if(lhs->noderep == nonterm)
				processOperator(table, lhs);
			else
				rv_emit(table, lhs);

			if(rhs->noderep == nonterm)
				processOperator(table, rhs);
			else
				rv_emit(table, rhs);

			// Check if we're doing float operations
			isFloat = isFloatExpression(table, lhs) || isFloatExpression(table, rhs);

			switch(ptr->token.number) {
				case ADD:		emit0(isFloat ? "addf" : "add");		break;
				case SUB:		emit0(isFloat ? "subf" : "sub");		break;
				case MUL:		emit0(isFloat ? "multf" : "mult");		break;
				case DIV:		emit0(isFloat ? "divf" : "div");		break;
				case REMAINDER:	emit0("mod");		break;
				case EQ:		emit0(isFloat ? "eqf" : "eq");		break;
				case NE:		emit0(isFloat ? "nef" : "ne");		break;
				case GT:		emit0(isFloat ? "gtf" : "gt");		break;
				case LT:		emit0(isFloat ? "ltf" : "lt");		break;
				case GE:		emit0(isFloat ? "gef" : "ge");		break;
				case LE:		emit0(isFloat ? "lef" : "le");		break;
				case LOGICAL_AND:	emit0("and");	break;
				case LOGICAL_OR:	emit0("or");	break;
			}
			break;
		}
		case UNARY_MINUS:	case LOGICAL_NOT:
		{
			Node *p = ptr->son;
			if(p->noderep == nonterm)
				processOperator(table, p);
			else
				rv_emit(table, p);
			
			switch(ptr->token.number) {
				case UNARY_MINUS:	emit0("neg");	break;
				case LOGICAL_NOT:	emit0("notop");	break;
			}
			break;
		}
		case INDEX:
		{
			Node *indexExp = ptr->son->brother;

			if(indexExp->noderep == nonterm)
				processOperator(table, indexExp);
			else
				rv_emit(table,indexExp);

			SymbolTable * findTable = table;
			lookupSymbol(ptr->son->token.value, &findTable, &stIndex);

			if(stIndex == -1) {
				printf("undefined variable: %s\n", ptr->son->token.value);
				return;
			}

			emit2("lda", findTable->base, findTable->symbols[stIndex].offset);
			emit0("add");
			if(!lvalue)
				emit0("ldi");
			break;
		}
		case PRE_INC:	case PRE_DEC:	case POST_INC:	case POST_DEC:
		{
			Node *p = ptr->son;
			Node *q;
			int stIndex;
			SymbolTable *findTable = table;

			if(p->noderep == nonterm)
				processOperator(table, p);
			else
				rv_emit(table, p);

			q = p;
			while(q->noderep != terminal)
				q = q->son;

			if(!q || (q->token.number != IDENT)) {
				fprintf(file,"increment/decrement operators can not be applied in expression\n");
				return;
			}

			lookupSymbol(q->token.value, &findTable, &stIndex);
            if(stIndex == -1) return;
			
			if((assignFlag == 1) && (ptr->token.number == POST_INC || ptr->token.number == POST_DEC))
				emit0("dup");

			switch(ptr->token.number) {
				case PRE_INC:	emit0("inc");	break;
				case PRE_DEC:	emit0("dec");	break;
				case POST_INC:	emit0("inc");	break;
				case POST_DEC:	emit0("dec");	break;
			}

			if((assignFlag == 1)&&(ptr->token.number == PRE_INC || ptr->token.number == PRE_DEC))
				emit0("dup");

			if(p->noderep == terminal) {
				findTable = table;
				lookupSymbol(p->token.value, &findTable, &stIndex);
				if(stIndex == -1)
					return;

				emit2("str", findTable->base , findTable->symbols[stIndex].offset);
			} else if(p->token.number == INDEX) {
				lvalue = 1;
				processOperator(table, p);
				lvalue = 0;
				emit0("swp");
				emit0("sti");
			}
            else printf("error increase/decrease operators\n");
			break;
		}
		case DOT_ACCESS:
		{
			// Handle struct.field access
			// ptr->son is the struct variable, ptr->son->brother is the field name
			Node *structNode = ptr->son;
			Node *fieldNode = structNode->brother;
			
			if(!structNode || !fieldNode || fieldNode->token.number != IDENT) {
				fprintf(file, "DOT_ACCESS error: invalid syntax\n");
				break;
			}
			
			// Look up struct variable
			SymbolTable *findTable = table;
			int stIndex;
			lookupSymbol(structNode->token.value, &findTable, &stIndex);
			
			if(stIndex == -1) {
				fprintf(file, "DOT_ACCESS error: undefined variable %s\n", structNode->token.value);
				break;
			}
			
			SymbolInfo *structSym = &findTable->symbols[stIndex];
			if(structSym->spec != STRUCT_SPEC || !structSym->structTable) {
				fprintf(file, "DOT_ACCESS error: %s is not a struct\n", structNode->token.value);
				break;
			}
			
			// Look up field in struct's field table
			SymbolTable *fieldTable = structSym->structTable;
			int fieldIndex = -1;
			for(int i = 0; i < fieldTable->count; i++) {
				if(strcmp(fieldTable->symbols[i].id, fieldNode->token.value) == 0) {
					fieldIndex = i;
					break;
				}
			}
			
			if(fieldIndex == -1) {
				fprintf(file, "DOT_ACCESS error: struct %s has no field %s\n", 
					structSym->structName, fieldNode->token.value);
				break;
			}
			
			// Generate code: lda base offset (struct address) + field_offset, then ldi/sti
			emit2("lda", findTable->base, structSym->offset);  // Address of struct
			emit1("ldc", fieldTable->symbols[fieldIndex].offset);  // Field offset
			emit0("add");  // Compute field address
			
			if(lvalue) {
				// For lvalue (assignment target), leave address on stack
				// The assignment operator will use sti
			} else {
				// For rvalue, load the value
				// For float fields, we need to load 2 words (double)
				if(fieldTable->symbols[fieldIndex].spec == FLOAT_SPEC) {
					// Store address temporarily, load double
					emit0("ldi");  // Load first word (low)
					emit2("lda", findTable->base, structSym->offset);
					emit1("ldc", fieldTable->symbols[fieldIndex].offset + 1);
					emit0("add");
					emit0("ldi");  // Load second word (high)
				} else {
					emit0("ldi");
				}
			}
			break;
		}
		case ARROW_ACCESS:
		{
			// Handle pointer->field (equivalent to (*pointer).field)
			Node *ptrNode = ptr->son;
			Node *fieldNode = ptrNode->brother;
			
			if(!ptrNode || !fieldNode || fieldNode->token.number != IDENT) {
				fprintf(file, "ARROW_ACCESS error: invalid syntax\n");
				break;
			}
			
			// First, evaluate the pointer to get the address
			if(ptrNode->noderep == nonterm)
				processOperator(table, ptrNode);
			else
				rv_emit(table, ptrNode);
			
			// Now we have the address on stack - we need to find the struct type
			// For simplicity, we'll look up the pointer variable to get its type
			SymbolTable *findTable = table;
			int stIndex = -1;
			
			if(ptrNode->noderep == terminal && ptrNode->token.number == IDENT) {
				lookupSymbol(ptrNode->token.value, &findTable, &stIndex);
			}
			
			if(stIndex == -1 || !findTable->symbols[stIndex].structTable) {
				fprintf(file, "ARROW_ACCESS error: pointer type not found\n");
				break;
			}
			
			// Look up field in struct's field table
			SymbolTable *fieldTable = findTable->symbols[stIndex].structTable;
			int fieldIndex = -1;
			for(int i = 0; i < fieldTable->count; i++) {
				if(strcmp(fieldTable->symbols[i].id, fieldNode->token.value) == 0) {
					fieldIndex = i;
					break;
				}
			}
			
			if(fieldIndex == -1) {
				fprintf(file, "ARROW_ACCESS error: field %s not found\n", fieldNode->token.value);
				break;
			}
			
			// At this point, stack has the base address
			// Add the field offset
			emit1("ldc", fieldTable->symbols[fieldIndex].offset);
			emit0("add");
			
			if(lvalue) {
				// For lvalue, leave address on stack
			} else {
				// For rvalue, load the value
				emit0("ldi");
			}
			break;
		}
		case ADDRESS_OF:
		{
			// Handle &variable - load address of variable
			Node *operand = ptr->son;
			
			if(!operand) {
				fprintf(file, "ADDRESS_OF error: missing operand\n");
				break;
			}
			
			// If operand is a simple identifier
			if(operand->noderep == terminal && operand->token.number == IDENT) {
				SymbolTable *findTable = table;
				int stIndex;
				lookupSymbol(operand->token.value, &findTable, &stIndex);
				
				if(stIndex == -1) {
					fprintf(file, "ADDRESS_OF error: undefined variable %s\n", operand->token.value);
					break;
				}
				
				// Emit lda to load the address
				emit2("lda", findTable->base, findTable->symbols[stIndex].offset);
			}
			// If operand is a DOT_ACCESS (e.g., &p.x)
			else if(operand->noderep == nonterm && operand->token.number == DOT_ACCESS) {
				// Process DOT_ACCESS in lvalue mode to get the address
				lvalue = 1;
				processOperator(table, operand);
				lvalue = 0;
				// The address is already on the stack
			}
			else {
				fprintf(file, "ADDRESS_OF error: can only take address of lvalue\n");
			}
			break;
		}
		case DEREFERENCE:
		{
			// Handle *pointer - dereference pointer
			Node *operand = ptr->son;
			
			if(!operand) {
				fprintf(file, "DEREFERENCE error: missing operand\n");
				break;
			}
			
			// Evaluate the pointer expression to get the address
			if(operand->noderep == nonterm)
				processOperator(table, operand);
			else
				rv_emit(table, operand);
			
			// Now we have an address on the stack
			if(lvalue) {
				// For lvalue (assignment target), leave address on stack
				// The assignment operator will use sti
			} else {
				// For rvalue, dereference using ldi
				emit0("ldi");
			}
			break;
		}
		case CALL:
		{
			Node *p = ptr->son;
			char *functionName;
			int stIndex;
			int noArguments;

			SymbolTable * findTable = table;
            if(checkPredefined(table,p)) break;
			
            functionName = p->token.value;
			lookupSymbol(functionName, &findTable, &stIndex);
			
			if(stIndex == -1) {
				printf("%s: undefined function\n",functionName);
				break;
			}
			noArguments = findTable->symbols[stIndex].width;
			
			emit0("ldp");
			p = p->brother->son;

			while(p) {
				if(p->noderep == nonterm)
					processOperator(table, p);
				else
					rv_emit(table, p);

				noArguments --;
				p = p->brother;
			}

			if(noArguments > 0) 
				printf("%s: too few actual arguments\n", functionName);
			if(noArguments < 0) 
				printf("%s: too many actual arguments\n", functionName);

			emitJump("call", ptr->son->token.value);
			break;
		}		
	}
}


/* Process statement nodes (if/for/while/return/etc.) and manage loop/switch flow labels. */
void processStatement(SymbolTable *table, Node *ptr) {
	Node *p, *q;
	char *startLabel, *endLabel;

	switch(ptr->token.number) {
		case COMPOUND_ST:
			p = ptr->son->brother;
			p = p->son;
			while (p) {
				processStatement(table, p);
				p = p->brother;
			}
			break;
		case EXP_ST:
			if(ptr->son != NULL) processOperator(table, ptr->son);
			break;
		case RETURN_ST:
			if (ptr->son != NULL) {
				p = ptr->son;
				if(p->noderep == nonterm)
					processOperator(table, p);
				else
					rv_emit(table, p);
				emit0("retv");
			}
			else
				emit0("ret");
			returnFlag = 1;
			break;
		case CONTINUE_ST:
			findFlow(flowTable,LOOP_QUAL, &startLabel, &endLabel);
			if(startLabel == 0) {
				printf("Error: 'continue' statement not within a loop\n");
				return;
			}
			emitJump("ujp",startLabel);
			break;
		case BREAK_ST:
			findFlow(flowTable, LOOP_QUAL, &startLabel, &endLabel);
			if(startLabel == 0) {
				printf("Error: 'break' statement not within a loop\n");
				return;
			}
			emitJump("ujp",endLabel);
			break;
		case IF_ST:
		{
			char label[LABEL_SIZE];

			genLabel(label);
			processCondition(table, ptr->son);
			emitJump("fjp", label);
			processStatement(table, ptr->son->brother);
			emitLabel(label);
		}
		break;
		case IF_ELSE_ST:
		{
			char label1[LABEL_SIZE], label2[LABEL_SIZE]; 
			genLabel(label1);
			genLabel(label2);
			processCondition(table, ptr->son);
			emitJump("fjp", label1);
			processStatement(table,ptr->son->brother);
			emitJump("ujp", label2);
			emitLabel(label1);
			processStatement(table, ptr->son->brother->brother);
			emitLabel(label2);
		}
		break;
		case SWITCH_ST:
		{
			char label1[LABEL_SIZE], label2[LABEL_SIZE], label3[LABEL_SIZE];

			genLabel(label2);
			for(p = ptr->son->brother; p; p = p->brother) {
				switch(p->token.number) {
					case CASE_LST:
						genLabel(label1);
						pushFlow(flowTable, SWITCH_QUAL, label1, label2);
						for(q = p->son; q; q = q->brother) {
							switch(q->token.number) {
								case CASE_ST:
									processCondition(table, ptr->son->son->son);
									emit1("ldc", atoi(q->son->token.value));
									emit0("eq");
									emitJump("tjp",label1);
								break;
								case DEFAULT_ST:
									emitJump("ujp",label1);
								break;
							}
						}
						genLabel(label3);
						emitJump("ujp",label3);
					break;
					case CASE_EXP:
						emitLabel(label1);
						for(q = p->son; q; q=q->brother) 
							processStatement(table,q);
						popFlow(flowTable);
						emitLabel(label3);
					break;
				}
			}
			emitLabel(label2);
		}
		break;
		case FOR_ST:
		{
			char labelStart[LABEL_SIZE], labelContinue[LABEL_SIZE], labelEnd[LABEL_SIZE];

			// Process initialization
			for(p = ptr->son->son; p; p = p->brother) 
				processOperator(table, p);
			
			genLabel(labelStart);
			genLabel(labelContinue);
			genLabel(labelEnd);
			
			// Push loop context: continue jumps to increment, break jumps to end
			pushFlow(flowTable, LOOP_QUAL, labelContinue, labelEnd);
			
			// Label for loop condition check
			emitLabel(labelStart);
			processCondition(table, ptr->son->brother->son);
			emitJump("fjp", labelEnd);
			
			// Process loop body
			processStatement(table,ptr->son->brother->brother->brother);
			
			// Label for continue target (increment section)
			emitLabel(labelContinue);
			for(p = ptr->son->brother->brother->son; p; p= p->brother)
				processOperator(table,p);
			
			// Jump back to condition check
			emitJump("ujp",labelStart);
			
			// End of loop
			emitLabel(labelEnd);
			popFlow(flowTable);
		}
		break;
		case WHILE_ST:
		{
			char label1[LABEL_SIZE], label2[LABEL_SIZE];

			genLabel(label1);
			genLabel(label2);
			pushFlow(flowTable, LOOP_QUAL, label1, label2);
			emitLabel(label1);
			processCondition(table, ptr->son);
			emitJump("fjp", label2);
			processStatement(table, ptr->son->brother);
			emitJump("ujp", label1);
			emitLabel(label2);
			popFlow(flowTable);
		}
		break;
		default:
			printf("not yet implements(statement)\n");
			break;
	}
}

/* Evaluate a condition node: either process operator or emit rvalue. */
void processCondition(SymbolTable *table, Node *ptr) {
	if(ptr->noderep == nonterm)
		processOperator(table, ptr);
	else
		rv_emit(table,ptr);
}


/* Check and emit code for predefined runtime functions (read/write/strlen/strcpy/strcmp/sizeof). */
int checkPredefined(SymbolTable *table, Node *ptr) {
	Node *p = ptr;
	char *functionName;
	int noArguments;
	int stIndex;
	SymbolTable* findTable;
	functionName = p->token.value;

	if(strcmp(functionName,"read") == 0) {
		noArguments = 1;
		p = p->brother->son;
		while(p) {
			int typeCode = 0; // default to int
			
			if(p->noderep == nonterm) {
				// For struct field access (DOT_ACCESS/ARROW_ACCESS), set lvalue mode
				if(p->token.number == DOT_ACCESS || p->token.number == ARROW_ACCESS) {
					lvalue = 1;
					processOperator(table, p);
					lvalue = 0;
					
					// Now we need to determine the field type
					// For DOT_ACCESS: p->son is struct, p->son->brother is field
					Node *structNode = p->son;
					Node *fieldNode = (structNode) ? structNode->brother : NULL;
					
					if(structNode && fieldNode && fieldNode->token.value) {
						// Look up struct
						SymbolTable *findTable = table;
						int stIndex;
						lookupSymbol(structNode->token.value, &findTable, &stIndex);
						
						if(stIndex != -1 && findTable) {
							SymbolInfo *structSym = &findTable->symbols[stIndex];
							if(structSym && structSym->spec == STRUCT_SPEC && structSym->structTable) {
								// Look up field
								SymbolTable *fieldTable = structSym->structTable;
								for(int i = 0; i < fieldTable->count; i++) {
									if(fieldTable->symbols[i].id && 
									   strcmp(fieldTable->symbols[i].id, fieldNode->token.value) == 0) {
										// Found field - determine its type
										typeSpecifier fieldType = fieldTable->symbols[i].spec;
										int fieldWidth = fieldTable->symbols[i].width;
										
										if(fieldType == INT_SPEC) {
											typeCode = 0;
										} else if(fieldType == FLOAT_SPEC) {
											typeCode = 1;
										} else if(fieldType == STRING_SPEC) {
											typeCode = 2;
										} else if(fieldType == CHAR_SPEC) {
											typeCode = (fieldWidth > 1) ? 2 : 3;
										} else if(fieldType == BOOL_SPEC) {
											typeCode = 4;
										}
										break;
									}
								}
							}
						}
					}
					emit1("rd", typeCode);
				} else {
					// Other complex expressions - just process
					processOperator(table, p);
				}
			}
			else {
				findTable = table;
				lookupSymbol(p->token.value, &findTable, &stIndex);
				if(stIndex == -1)
					return 0;
				
				// Emit lda to get address of variable
				emit2("lda", findTable->base, findTable->symbols[stIndex].offset);
				
				// Determine type and emit typed read instruction
				// rd <type> where type: 0=int, 1=float, 2=string, 3=char, 4=bool
				int typeCode = 0; // default to int
				typeSpecifier varType = findTable->symbols[stIndex].spec;
				int varWidth = findTable->symbols[stIndex].width;
				
				if(varType == INT_SPEC) {
					typeCode = 0;
				} else if(varType == FLOAT_SPEC) {
					typeCode = 1;
				} else if(varType == STRING_SPEC) {
					typeCode = 2;
				} else if(varType == CHAR_SPEC) {
					// If char array (width > 1), treat as string
					if(varWidth > 1) {
						typeCode = 2;  // String (char array)
					} else {
						typeCode = 3;  // Single char
					}
				} else if(varType == BOOL_SPEC) {
					typeCode = 4;
				}
				
				emit1("rd", typeCode);
			}
			noArguments--;
			p = p->brother;
		}

		if(noArguments > 0) printf("%s: too few actual arguments\n", functionName);
		else if(noArguments < 0) printf("%s: too many actual arguments\n", functionName);

		return 1;
	}
	else if(strcmp(functionName, "write") == 0) {
		noArguments = 1;
		emit0("ldp");
		p = p->brother->son;
		while(p) {
			if(p->noderep == nonterm) {
				// Check for struct field access (DOT_ACCESS/ARROW_ACCESS)
				if(p->token.number == DOT_ACCESS || p->token.number == ARROW_ACCESS) {
					// Need to determine field type for proper handling
					Node *structNode = p->son;
					Node *fieldNode = structNode->brother;
					
					if(structNode && fieldNode) {
						// Look up struct
						SymbolTable *findTable = table;
						int stIndex;
						lookupSymbol(structNode->token.value, &findTable, &stIndex);
						
						if(stIndex != -1) {
							SymbolInfo *structSym = &findTable->symbols[stIndex];
							if(structSym->spec == STRUCT_SPEC && structSym->structTable) {
								// Look up field
								SymbolTable *fieldTable = structSym->structTable;
								for(int i = 0; i < fieldTable->count; i++) {
									if(strcmp(fieldTable->symbols[i].id, fieldNode->token.value) == 0) {
										// Found field - check its type
										typeSpecifier fieldType = fieldTable->symbols[i].spec;
										int fieldWidth = fieldTable->symbols[i].width;
										
										if(fieldType == FLOAT_SPEC) {
											// For float struct field, use ldf_var-style loading
											emit2("lda", findTable->base, structSym->offset);
											emit1("ldc", fieldTable->symbols[i].offset);
											emit0("add");
											// Load the double (2 words) using ldi twice
											// This mimics what ldf_var does
											emit0("ldi");  // Load first word
											emit2("lda", findTable->base, structSym->offset);
											emit1("ldc", fieldTable->symbols[i].offset + 1);
											emit0("add");
											emit0("ldi");  // Load second word  
											emit1("ldc", 0x40000000); // Float marker
										} else if((fieldType == STRING_SPEC || fieldType == CHAR_SPEC) && fieldWidth > 1) {
											// Char array field
											emit2("lda", findTable->base, structSym->offset);
											emit1("ldc", fieldTable->symbols[i].offset);
											emit0("add");
											emit1("ldc", fieldWidth);
											emit1("ldc", 0x50000000); // String marker
										} else {
											// Regular field - process normally
											processOperator(table, p);
											if(fieldType == CHAR_SPEC) {
												emit1("ldc", 0x30000000); // Char marker
											} else if(fieldType == BOOL_SPEC) {
												emit1("ldc", 0x20000000); // Bool marker
											}
										}
										goto field_handled;
									}
								}
							}
						}
					}
				}
				processOperator(table, p);
				field_handled: ;
			}
			else {
				// Handle string literals directly
				if(p->token.number == STRING_LITERAL) {
					emitString("lds", p->token.value);
				}
				// Handle char literals directly
				else if(p->token.number == CHAR_LITERAL) {
					int charVal = p->token.value[1];
					if(p->token.value[1] == '\\' && p->token.value[2]) {
						switch(p->token.value[2]) {
							case 'n': charVal = '\n'; break;
							case 't': charVal = '\t'; break;
							case 'r': charVal = '\r'; break;
							case '0': charVal = '\0'; break;
							case '\\': charVal = '\\'; break;
							case '\'': charVal = '\''; break;
							default: charVal = p->token.value[2]; break;
						}
					}
					emit1("ldc", charVal);
					emit1("ldc", 0x30000000); // Char marker for write()
				}
				// Handle float numbers directly
				else if(p->token.number == FLOAT_NUMBER) {
					emitFloat("ldf", atof(p->token.value));
					emit1("ldc", 0x40000000); // Float marker for write()
				}
				// Handle integer numbers directly
				else if(p->token.number == NUMBER) {
					emit1("ldc", atoi(p->token.value));
				}
				// Handle bool literals directly
				else if(p->token.number == BOOL_LITERAL) {
					emit1("ldc", atoi(p->token.value));
					emit1("ldc", 0x20000000); // Bool marker for write()
				}
				// Handle variable identifiers
				else {
					findTable = table;
					lookupSymbol(p->token.value, &findTable, &stIndex);
					if(stIndex == -1)
						return 0;
					
					typeSpecifier varType = findTable->symbols[stIndex].spec;
					int varWidth = findTable->symbols[stIndex].width;
					
					// Load the variable and push type marker for write()
					if(varType == FLOAT_SPEC) {
						emit2("ldf_var", findTable->base, findTable->symbols[stIndex].offset);
						emit1("ldc", 0x40000000); // Float marker
					}
					else if(varType == STRING_SPEC || (varType == CHAR_SPEC && varWidth > 1)) {
						// String variable or char array - push address and length, then marker
						emit2("lda", findTable->base, findTable->symbols[stIndex].offset);
						emit1("ldc", varWidth); // Buffer size
						emit1("ldc", 0x50000000); // String/char array marker
					}
					else if(varType == CHAR_SPEC) {
						// Single char
						emit2("lod", findTable->base, findTable->symbols[stIndex].offset);
						emit1("ldc", 0x30000000); // Char marker
					}
					else if(varType == BOOL_SPEC) {
						emit2("lod", findTable->base, findTable->symbols[stIndex].offset);
						emit1("ldc", 0x20000000); // Bool marker
					}
					else if(varType == STRUCT_SPEC) {
						// For struct, we need to write each field
						// Push struct address and size, then marker
						emit2("lda", findTable->base, findTable->symbols[stIndex].offset);
						emit1("ldc", findTable->symbols[stIndex].width); // Struct size
						emit1("ldc", 0x10000000); // Struct marker
						// Note: Struct writing will need special handling in write function
					}
					else {
						// INT or other types
						emit2("lod", findTable->base, findTable->symbols[stIndex].offset);
						// No marker for int (default)
					}
				}
			}
			noArguments--;
			p = p->brother;
		}

		if(noArguments > 0) printf("%s: too few actual arguments\n", functionName);
		else if(noArguments < 0) printf("%s: too many actual arguments\n", functionName);

		emitJump("call", functionName);
		return 1;

	}
	else if( strcmp(functionName,"lf") == 0 ) {
		emitJump("call",functionName);
		return 1;
	}
	else if( strcmp(functionName,"strlen") == 0 ) {
		// strlen(str) - expects 1 argument (string address)
		noArguments = 1;
		p = p->brother->son;
		while(p) {
			if(p->noderep == nonterm)
				processOperator(table, p);
			else {
				// Load address of string variable
				findTable = table;
				lookupSymbol(p->token.value, &findTable, &stIndex);
				if(stIndex == -1) return 0;
				emit2("lda", findTable->base, findTable->symbols[stIndex].offset);
			}
			noArguments--;
			p = p->brother;
		}
		emitJump("call", functionName);
		return 1;
	}
	else if( strcmp(functionName,"strcpy") == 0 ) {
		// strcpy(dest, src) - expects 2 arguments (dest address, src address)
		noArguments = 2;
		p = p->brother->son;
		while(p) {
			if(p->noderep == nonterm)
				processOperator(table, p);
			else {
				// Load address of string variable
				findTable = table;
				lookupSymbol(p->token.value, &findTable, &stIndex);
				if(stIndex == -1) return 0;
				emit2("lda", findTable->base, findTable->symbols[stIndex].offset);
			}
			noArguments--;
			p = p->brother;
		}
		emitJump("call", functionName);
		return 1;
	}
	else if( strcmp(functionName,"strcmp") == 0 ) {
		// strcmp(s1, s2) - expects 2 arguments (s1 address, s2 address)
		noArguments = 2;
		p = p->brother->son;
		while(p) {
			if(p->noderep == nonterm)
				processOperator(table, p);
			else {
				// Load address of string variable
				findTable = table;
				lookupSymbol(p->token.value, &findTable, &stIndex);
				if(stIndex == -1) return 0;
				emit2("lda", findTable->base, findTable->symbols[stIndex].offset);
			}
			noArguments--;
			p = p->brother;
		}
		emitJump("call", functionName);
		return 1;
	}
	else if( strcmp(functionName,"sizeof") == 0 ) {
		// sizeof(var) - computes size in BYTES at compile time
		noArguments = 1;
		p = p->brother->son;
		
		if(p) {
			int sizeInBytes = 0;
			
			if(p->noderep == nonterm) {
				// For complex expressions, try to determine type
				// For now, default to pointer size (8 bytes)
				sizeInBytes = SIZEOF_POINTER;
			}
			else {
				// Look up variable in symbol table
				findTable = table;
				lookupSymbol(p->token.value, &findTable, &stIndex);
				
				if(stIndex == -1) return 0;
				
				// Get variable information
				SymbolInfo *sym = &findTable->symbols[stIndex];
				
				// Compute actual size in bytes using type information
				sizeInBytes = computeSizeofInBytes(findTable, 
					sym->spec, 
					sym->width, 
					sym->structTable);
			}
			
			// Push the size in bytes as a compile-time constant
			emit1("ldc", sizeInBytes);
			noArguments--;
		}
		
		if(noArguments > 0) printf("%s: too few actual arguments\n", functionName);
		
		// Note: sizeof is compile-time only, size is already on stack as constant
		return 1;
	}
	
	return 0;
}

// Helper function to compute sizeof in bytes (compile-time evaluation)
int computeSizeofInBytes(SymbolTable *table, typeSpecifier type, int width, SymbolTable *structTable) {
	int elementSize = 0;
	int arrayLength = 1;  // Default for scalars
	
	// Determine base element size in bytes
	switch(type) {
		case INT_SPEC:
			elementSize = SIZEOF_INT;      // 4 bytes
			arrayLength = width;           // width = 1 for scalar, N for array[N]
			break;
		case FLOAT_SPEC:
			elementSize = SIZEOF_FLOAT;    // 4 bytes (logical size)
			// VM stores floats as 2 words, so width=2 for scalar, 2*N for array[N]
			arrayLength = width / 2;       // Convert word count to element count
			break;
		case CHAR_SPEC:
			elementSize = SIZEOF_CHAR;     // 1 byte
			arrayLength = width;           // width = 1 for scalar, N for array[N]
			break;
		case BOOL_SPEC:
			elementSize = SIZEOF_BOOL;     // 4 bytes
			arrayLength = width;           // width = 1 for scalar, N for array[N]
			break;
		case POINTER_SPEC:
			elementSize = SIZEOF_POINTER;  // 8 bytes
			arrayLength = width;
			break;
		case STRUCT_SPEC:
			// For structs, compute size by summing field sizes
			if(structTable) {
				int totalSize = 0;
				for(int i = 0; i < structTable->count; i++) {
					totalSize += computeSizeofInBytes(table, 
						structTable->symbols[i].spec,
						structTable->symbols[i].width,
						structTable->symbols[i].structTable);
				}
				return totalSize;
			}
			return 0;
		default:
			return 0;
	}
	
	// For arrays: multiply element size by array length
	return elementSize * arrayLength;
}

void genLabel(char *label) {
	static int labelNum = 0;
	sprintf(label, "$$%d", labelNum++);
}

void codeGen(Node *root, FILE *ucoFile) {
	Node *p = root;
	int i;
	file = ucoFile;
	SymbolTable *globalTable = initSymbolTable();
	globalStructTable = initStructTypeTable();
	flowTable = initFlowTable();

	// First pass: process struct type definitions
	for(p = root->son; p; p = p->brother) {
		if(p->token.number == STRUCT_DCL)
			processStructDeclaration(p);
	}

	// Second pass: process global declarations and function headers
	for(p = root->son; p; p = p->brother) {
		if(p->token.number == DCL)
			processDeclaration(globalTable, p->son);
		else if(p->token.number == FUNC_DEF)
			processFuncHeader(globalTable, p);
	}
	
	for(i = 0 ; i < globalTable->count; i++) 
		if( globalTable->symbols[i].qual == VAR_QUAL || globalTable->symbols[i].qual == CONST_QUAL )
			emitSym("sym",globalTable->base, globalTable->symbols[i].offset, globalTable->symbols[i].width);
	
	// Third pass: process function definitions
	for( p = root->son; p; p = p->brother ) 
    	if(p->token.number == FUNC_DEF)
			processFunction(globalTable, p);
	
	emit1("bgn", globalTable->offset - 1);
	emit0("ldp");
	emitJump("call","main");
	emit0("end");
}