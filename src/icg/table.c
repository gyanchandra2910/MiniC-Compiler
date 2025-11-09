#include "table.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

SymbolTable* createSymbolTable(SymbolTable *parent, int base) {
	/* Create and initialize a new symbol table with given parent and base. */
	SymbolTable* table = (SymbolTable *)malloc(sizeof(SymbolTable));

	table->parent = parent;
	table->offset = 1;
	table->base   = base;
	table->count  = 0;

	return table;
}

SymbolTable* initSymbolTable() {
	return createSymbolTable(NULL, 1);
}

/* Search for an identifier in the given table and parent scopes; returns index via findIdx. */
void lookupSymbol(char *findId, SymbolTable** foundTable, int* findIdx) {
	if((*foundTable) == NULL) {
		*findIdx = -1;
		return;
	}

	for(int i = 0; i < (*foundTable)->count; i++) {
		if(strcmp((*foundTable)->symbols[i].id, findId) == 0) {
			*findIdx = i; 
			return;
		}
	}

	(*foundTable) = (*foundTable)->parent;
	lookupSymbol(findId,foundTable, findIdx);
}

/* Insert a symbol into the current table; returns index if found in the same scope, else -1. */
int insertSymbol(SymbolTable *table, typeQualifier qual, typeSpecifier spec, char *id, int width, int initialValue) {
	int symIdx;
	SymbolTable *findTable = table;
	lookupSymbol(id,&findTable,&symIdx);
	
	if (findTable == table && symIdx != -1) {
		printf("returned\n");
		return symIdx;
	}

	int top = table->count;
	table->symbols[top].id = id;
	table->symbols[top].qual = qual;
	table->symbols[top].spec = spec;
	table->symbols[top].width = width;
	table->symbols[top].offset = table->offset;
	table->symbols[top].initialValue = initialValue;
	table->symbols[top].floatInitValue = 0.0;
	table->symbols[top].stringInitValue = NULL;
	table->symbols[top].structName = NULL;
	table->symbols[top].structTable = NULL;
	table->symbols[top].pointerTo = NONE_SPEC;
	table->count++;

	if(qual != FUNC_QUAL && qual != CONST_QUAL) 
		table->offset += width;
	
	return -1;
}

/* Initialize a flow control table used to manage loop/switch labels. */
FlowTable * initFlowTable() {
    FlowTable* table = (FlowTable *)malloc(sizeof(FlowTable));
    table->count = 0;
    return table;
}

/* Find the nearest flow entry of the given qualifier and return its start/end labels. */
void findFlow(FlowTable* table,typeQualifier qual, char** startLabel, char** endLabel) {
	for(int i = table->count-1; i >= 0; i--) {
		if(table->flows[i].qual == qual) {
			*startLabel = (table->flows[i].startLabel);
			*endLabel = (table->flows[i].endLabel);
			return;
		}	
	}

	*startLabel = 0;
	*endLabel = 0;
}

/* Return the start/end labels of the top flow entry without removing it. */
void topFlow(FlowTable* table, char** startLabel, char** endLabel) {
	int count = table->count;

	if(count == 0) {
		*startLabel = 0;
		*endLabel = 0;
		return;
	}

	count--;
	*startLabel = (table->flows[count].startLabel);
	*endLabel = (table->flows[count].endLabel);
}

/* Push a new flow entry (qualifier and labels) onto the flow stack. */
void pushFlow(FlowTable * table, typeQualifier qual, char* startLabel, char* endLabel) {
	int count = table->count++;
	table->flows[count].qual = qual;
	table->flows[count].startLabel = (char *)malloc(sizeof(char) * LABEL_SIZE);
	table->flows[count].endLabel   = (char *)malloc(sizeof(char) * LABEL_SIZE);
    
	strcpy(table->flows[count].startLabel, startLabel);
	strcpy(table->flows[count].endLabel, endLabel);
}

/* Pop the most recent flow entry and free its labels. */
void popFlow(FlowTable * table) { 
	int count = table->count--;
	if( count > 0 ) {
		free(table->flows[count].startLabel);
		free(table->flows[count].endLabel);
	}
}

/* Create and initialize a struct-type table to hold user-defined struct definitions. */
StructTypeTable* initStructTypeTable() {
    StructTypeTable* table = (StructTypeTable *)malloc(sizeof(StructTypeTable));
    table->count = 0;
    return table;
}

/* Lookup a struct type definition by name; returns NULL if not found. */
StructTypeDef* lookupStructType(StructTypeTable* table, char* name) {
	for(int i = 0; i < table->count; i++) {
		if(strcmp(table->types[i].name, name) == 0) {
			return &table->types[i];
		}
	}
	return NULL;
}

/* Insert a named struct type into the struct type table with its field symbol table and size. */
void insertStructType(StructTypeTable* table, char* name, SymbolTable* fieldTable, int size) {
	int idx = table->count++;
	table->types[idx].name = (char*)malloc(strlen(name) + 1);
	strcpy(table->types[idx].name, name);
	table->types[idx].fieldTable = fieldTable;
	table->types[idx].size = size;
}
