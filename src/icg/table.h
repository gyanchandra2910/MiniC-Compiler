#define LABEL_SIZE		8
#define SYM_TABLE_SIZE  512

// Canonical type sizes in bytes
#define SIZEOF_INT      4
#define SIZEOF_FLOAT    4
#define SIZEOF_CHAR     1
#define SIZEOF_BOOL     4
#define SIZEOF_POINTER  8

typedef enum {
	NONE_SPEC, VOID_SPEC, INT_SPEC, FLOAT_SPEC, CHAR_SPEC, STRING_SPEC, BOOL_SPEC, STRUCT_SPEC, POINTER_SPEC
} typeSpecifier;

typedef enum{
	NONE_QUAL, CONST_QUAL, VAR_QUAL, FUNC_QUAL, LOOP_QUAL, SWITCH_QUAL
} typeQualifier;

typedef struct SymbolInfo {
	char *id;
	typeQualifier qual;
	typeSpecifier spec;
	int width;
	int offset;
	int initialValue;
	double floatInitValue;
	char *stringInitValue;
	char *structName;        // For struct types: name of the struct
	struct SymbolTable *structTable;  // For struct types: field symbol table
	typeSpecifier pointerTo; // For pointer types: what it points to
} SymbolInfo;

typedef struct SymbolTable {
	int count;
	int offset;
	int base;
	SymbolInfo symbols[SYM_TABLE_SIZE];
	struct SymbolTable *parent;
} SymbolTable;

typedef struct FlowInfo{
	char* startLabel; 
	char* endLabel;
	typeQualifier qual;
} FlowInfo;
typedef struct FlowTable {
	int count;
	FlowInfo flows[SYM_TABLE_SIZE];
} FlowTable;

// Struct type definition table
typedef struct StructTypeDef {
	char *name;
	SymbolTable *fieldTable;
	int size;  // Total size in words
} StructTypeDef;

typedef struct StructTypeTable {
	int count;
	StructTypeDef types[SYM_TABLE_SIZE];
} StructTypeTable;

SymbolTable* createSymbolTable(SymbolTable *parent, int base);
SymbolTable* initSymbolTable();

void lookupSymbol(char* findId, SymbolTable** foundTable, int* findIdx);
int insertSymbol(SymbolTable* table, typeQualifier qual, typeSpecifier spec, char* id, int width, int initialValue);

StructTypeTable* initStructTypeTable();
StructTypeDef* lookupStructType(StructTypeTable* table, char* name);
void insertStructType(StructTypeTable* table, char* name, SymbolTable* fieldTable, int size);

FlowTable* initFlowTable();
void findFlow(FlowTable* table,typeQualifier qual, char** startLabel, char** endLabel);
void topFlow(FlowTable* table, char** startLabel, char** endLabel);
void pushFlow(FlowTable* table,typeQualifier qual, char* startLabel, char* endLabel);
void popFlow(FlowTable* table);
