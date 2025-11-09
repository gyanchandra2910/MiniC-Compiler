/* modified by juyoon, from here... */
/* Compiler lecture's report code.
 * The code is suggested by professor but will make changes later.
*/
#include <stdio.h>

//#include <iostream.h>
//#include <fstream.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define _CRT_SECURE_NO_WARNINGS 

#include <cstdio>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <locale>

using namespace std;

/* ... to here, to relect new standard of c++ */

const int MAXINSTR = 2000;
const int MAXLABELS = 500;
const int STACKSIZE = 2000;
const int LABELSIZE = 10;
const int NO_OPCODES = 59;             // Extended for new opcodes
const int MAXSTRINGS = 100;            // Maximum number of string literals

ifstream inputFile;
ofstream outputFile;

// Simple string table for string literals
char* stringTable[MAXSTRINGS];
int stringCount = 0;

enum opcode {
	notop, neg, incop, decop, dupl, swp, add, sub, mult, divop,
	modop, andop, orop, gt, lt, ge, le, eq, ne,
	lod, ldc, lda, ldi, ldp, str, sti, ujp, tjp, fjp,
	call, ret, retv, chkh, chkl, nop, proc, endop, bgn, sym,
	dump, ldf, ldf_var, stf, addf, subf, multf, divf, gtf, ltf,
	gef, lef, eqf, nef, i2f, f2i, lds, sts, rd, none
};

const char* opcodeName[NO_OPCODES] = {
	"notop", "neg",  "inc", "dec", "dup", "swp", "add",
	"sub",   "mult", "div", "mod", "and", "or",  "gt",
	"lt",    "ge",   "le",  "eq",  "ne",  "lod", "ldc",
	"lda",   "ldi",  "ldp", "str", "sti", "ujp", "tjp",
	"fjp",   "call", "ret", "retv","chkh","chkl","nop",
	"proc",  "end",  "bgn", "sym", "dump","ldf", "ldf_var",
	"stf",   "addf", "subf","multf","divf","gtf", "ltf",
	"gef",   "lef",  "eqf", "nef", "i2f", "f2i", "lds",
	"sts",   "rd",   "none"
};

int executable[NO_OPCODES] = {
	/* notop */ 1, /* neg */  1, /* inc */  1, /* dec */  1, /* dup */  1,
	/* swp */   1, /* add */  1, /* sub */  1, /* mult */ 1, /* div */  1,
	/* mod */   1, /* and */  1, /* or */   1, /* gt */   1, /* lt */   1,
	/* ge */    1, /* le */   1, /* eq */   1, /* ne */   1, /* lod */  1,
	/* ldc */   1, /* lda */  1, /* ldi */  1, /* ldp */  1, /* str */  1,
	/* sti */   1, /* ujp */  1, /* tjp */  1, /* fjp */  1, /* call */ 1,
	/* ret */   1, /* retv */ 1, /* chkh */ 1, /* chkl */ 1, /* nop */  0,
	/* proc */  1, /* end */  0, /* bgn */  0, /* sym */  0, /* dump */ 1,
	/* ldf */   1, /* ldf_var*/ 1, /* stf */ 1, /* addf */ 1, /* subf */ 1,
	/* multf */ 1, /* divf */  1, /* gtf */ 1, /* ltf */  1, /* gef */  1,
	/* lef */   1, /* eqf */   1, /* nef */ 1, /* i2f */  1, /* f2i */  1,
	/* lds */   1, /* sts */   1, /* rd */  1, /* none */ 0
};

int opcodeCycle[NO_OPCODES] = {
	/* notop */ 5, /* neg */   5, /* inc */  1, /* dec */   1, /* dup */    5,
	/* swp */  10, /* add */  10, /* sub */ 10, /* mult */ 50, /* div */  100,
	/* mod */ 100, /* and */  10, /* or */  10, /* gt */   20, /* lt */    20,
	/* ge */   20, /* le */   20, /* eq */  20, /* ne */   20, /* lod */    5,
	/* ldc */   5, /* lda */   5, /* ldi */ 10, /* ldp */  10, /* str */    5,
	/* sti */  10, /* ujp */  10, /* tjp */ 10, /* fjp */  10, /* call */  30,
	/* ret */  30, /* retv */ 30, /* chkh */ 5, /* chkl */  5, /* nop */    0,
	/* proc */ 30, /* end */   0, /* bgn */  0, /* sym */   0, /* dump */ 100,
	/* ldf */   5, /* ldf_var*/ 5, /* stf */ 5, /* addf */ 20, /* subf */  20,
	/* multf */60, /* divf */ 120, /* gtf */ 20, /* ltf */ 20, /* gef */   20,
	/* lef */  20, /* eqf */   20, /* nef */ 20, /* i2f */  5, /* f2i */    5,
	/* lds */   5, /* sts */    5, /* rd */  100, /* none */ 0
};

/* Counters for dynamic/static opcode usage. Initialized to zero at startup. */
long int dynamicCnt[NO_OPCODES] = {0};

/* Static opcode counters (kept for profiling); initialized to zero. */
int staticCnt[NO_OPCODES] = {0};

enum { FALSE, TRUE };
enum procIndex {
	READPROC = -1, WRITEPROC = -2, LFPROC = -3,
	STRLENPROC = -4, STRCPYPROC = -5, STRCMPPROC = -6,
	SIZEOFPROC = -7,
	UNDEFINED = -1000
};

typedef struct {
	int opcode;
	int value1;
	int value2;
	int value3;
	double fvalue;  // For float operations
} Instruction;

Instruction instrBuf[MAXINSTR];

void errmsg(char* s, const char* s2 = "")
{
	/* Print an error message to stderr and abort execution.
	 * s  : primary error message
	 * s2 : additional context (optional)
	 */
	cerr << "error !!!  " << s << ":  " << s2 << "\n";
	exit(1);
}

class UcodeiStack {
	int size;			// stack size
	int sp;				// stack pointer
	int* stackArray;	// stack Array
public:
	void push(int);		// stack push
	int pop();			// stack pop
	void pushDouble(double);  // push double value
	double popDouble();       // pop double value
	int top() { return sp; }	// return stack pointer 
	void spSet(int n) { sp = n; }	// stack pointer setting
	void dump();
	int& operator[](int);
	UcodeiStack(int);
	~UcodeiStack() { delete[] stackArray; }
};

class Label {
	struct fixUpList {
		int instrAddress;
		struct fixUpList* next;
	};
	struct labelEntry {
		char labelName[LABELSIZE];
		int address;
		struct fixUpList* instrList;
	};
	struct labelEntry labelTable[MAXLABELS];
	int labelCnt;
	void addFix(struct fixUpList*, int);
public:
	void insertLabel(char[], int);
	void findLabel(char[], int);
	void checkUndefinedLabel();
	Label();
	virtual ~Label() { }
};

class Assemble {
	int instrCnt;
	char lineBuffer[80];
	int bufIndex;
	Label labelProcess;
	char label[LABELSIZE];
	void getLabel();
	int getOpcode();
	int getOperand();
	void instrWrite();
public:
	void assemble();
	int startAddr;
	Assemble() {
		instrCnt = 0;
	}

};

class Interpret {
	UcodeiStack stack;
	int arBase;
	long int tcycle;
	long int exeCount;
	void predefinedProc(int);
	int findAddr(int);
	void statistic();
	// Helper functions for float operations
	void storeDouble(int addr, double value);
	double loadDouble(int addr);
public:
	void execute(int);
	Interpret();
	virtual ~Interpret() { }
};

UcodeiStack::UcodeiStack(int size)
{
	/* Construct a VM stack of given size and initialize registers.
	 * The VM expects several initial sentinel values on the stack.
	 */
	stackArray = new int[size];
	sp = -1;
	push(-1); push(-1); push(-1); push(0);
	push(0);   push(0); push(-1); push(1);
}

void UcodeiStack::push(int value)
{
	/* Push an integer value onto the VM stack. */
	if (sp == STACKSIZE) errmsg("push()", "Stack Overflow...");
	stackArray[++sp] = value;
}

int UcodeiStack::pop()
{
	/* Pop an integer value from the VM stack. */
	if (sp == 0) errmsg("pop()", "Stack Underflow...");
	return stackArray[sp--];
}

void UcodeiStack::pushDouble(double value)
{
	/* Push a double value onto the VM stack using two integer slots.
	 * The double is preserved by copying its raw bytes into two ints.
	 */
	union {
		double d;
		int i[2];
	} converter;
	converter.d = value;
	push(converter.i[0]);
	push(converter.i[1]);
}

double UcodeiStack::popDouble()
{
	/* Pop a double value previously stored as two integer slots. */
	union {
		double d;
		int i[2];
	} converter;
	converter.i[1] = pop();
	converter.i[0] = pop();
	return converter.d;
}

void UcodeiStack::dump()
{
	/* Debug helper: print a short dump of the top of the stack. */
	int i;

	cout << "stack dump (address : value)\n";
	for (i = sp - 10; i <= sp; ++i)
		cout << ' ' << i << " : " << stackArray[i] << "\n";
	cout << '\n';
}

int& UcodeiStack::operator[](int index)
{
	return stackArray[index];
}

Label::Label()
{
	int index;

	labelCnt = 6;
	
	strcpy(labelTable[0].labelName, "read");
	labelTable[0].address = READPROC;
	labelTable[0].instrList = NULL;

	strcpy(labelTable[1].labelName, "write"); /* modified by juyoon */
	labelTable[1].address = WRITEPROC;
	labelTable[1].instrList = NULL;

	strcpy(labelTable[2].labelName, "lf");
	labelTable[2].address = LFPROC;
	labelTable[2].instrList = NULL;

	strcpy(labelTable[3].labelName, "strlen");
	labelTable[3].address = STRLENPROC;
	labelTable[3].instrList = NULL;

	strcpy(labelTable[4].labelName, "strcpy");
	labelTable[4].address = STRCPYPROC;
	labelTable[4].instrList = NULL;

	strcpy(labelTable[5].labelName, "strcmp");
	labelTable[5].address = STRCMPPROC;
	labelTable[5].instrList = NULL;

	strcpy(labelTable[6].labelName, "sizeof");
	labelTable[6].address = SIZEOFPROC;
	labelTable[6].instrList = NULL;

	/* Initialize built-in labels and mark remaining entries undefined. */
	for (index = 7; index < MAXLABELS; index++)
		labelTable[index].address = UNDEFINED;
}

void Label::insertLabel(char label[], int value)
{
	struct fixUpList* ptr;
	int index;

	for (index = 0; (index <= labelCnt)
		&& strcmp(labelTable[index].labelName, label); index++);
	labelTable[index].address = value;

	if (index > labelCnt) {
		/* New label: record name and initialize fixup list. */
		strcpy(labelTable[index].labelName, label);
		labelCnt = index;
		labelTable[index].instrList = NULL;
	}
	else {
		ptr = labelTable[index].instrList;
		labelTable[index].instrList = NULL;
		while (ptr) {  // backpatching
			instrBuf[ptr->instrAddress].value1 = value;
			ptr = ptr->next;
		}
	}
}

void Label::findLabel(char label[], int instr)
{
	/* Find the label entry; if it doesn't exist create a fix-up
	 * list node so the caller's instruction can be backpatched later.
	 */
	struct fixUpList* ptr;
	int index;

	for (index = 0; (index <= labelCnt) && strcmp(label, labelTable[index].labelName); index++);
	if (index > labelCnt) { 
		/* not found: create fixup list node */
		strcpy(labelTable[index].labelName, label);
		labelCnt = index;
		ptr = new fixUpList;
		if (ptr == NULL) errmsg("findLabel()", "Out of memory -- new");
		labelTable[index].instrList = ptr;
		ptr->instrAddress = instr;
		ptr->next = NULL;
	}
	else {                
		/* found: either backpatch or append fix */
		ptr = labelTable[index].instrList;
		if (ptr) addFix(ptr, instr);
		else instrBuf[instr].value1 = labelTable[index].address;
	}
}

void Label::addFix(struct fixUpList* prev, int instr)
{
	/* Append a fixUpList node at the end of the list 'prev'.
	 * Used during label backpatching to record instructions that need
	 * their target address fixed later.
	 */
	struct fixUpList* succ;

	while (prev->next) prev = prev->next;
	succ = new fixUpList;
	if (succ == NULL) errmsg("addFix()", "Out of memory");
	succ->instrAddress = instr;
	succ->next = NULL;
	prev->next = succ;
}

void Label::checkUndefinedLabel()
{
	/* Verify that all labels have been defined; abort with error
	 * if any undefined label entries remain.
	 */
	int index;


/* Parse and write instruction listing for the assembled program. */
	for (index = 0; index <= labelCnt; index++)
		if (labelTable[index].address == UNDEFINED)
			errmsg("undefined label", labelTable[index].labelName);
}

void Assemble::getLabel()
{
	/* Extract a label name from the current lineBuffer at bufIndex and
	 * store it into the temporary `label` buffer. */
	int i;

	while (isspace(lineBuffer[bufIndex])) bufIndex++;

	for (i = 0; i <= LABELSIZE && !isspace(label[i] = lineBuffer[bufIndex]);
		bufIndex++, i++);
	label[i] = '\0';
}

int Assemble::getOpcode()
{
	/* Parse the opcode mnemonic from the current lineBuffer and return
	 * its corresponding opcode enum index. Aborts on unknown mnemonic.
	 */
	char mnemonic[10];  // enough for opcodes like "ldf_var"
	int index;

	bufIndex = 11; index = 0;

	while (index < 9 && !isspace(lineBuffer[bufIndex])) {
		mnemonic[index++] = lineBuffer[bufIndex++];
	}
	mnemonic[index] = '\0';

	for (index = notop; index < none; index++)
		if (!strcmp(mnemonic, opcodeName[index])) break;

	if (index == none) errmsg("Illegal opcode", mnemonic);
	return index;
}

int Assemble::getOperand()
{
	/* Parse the next integer operand from lineBuffer starting at bufIndex. */
	int result;


/* Output the instruction listing with source lines for readability. */
	while (isspace(lineBuffer[bufIndex])) bufIndex++;
	result = 0;
	while (isdigit(lineBuffer[bufIndex]) && lineBuffer[bufIndex] != '\n')
		result = 10 * result + (lineBuffer[bufIndex++] - '0');
	return result;
}

double getFloatOperand(char* lineBuffer, int& bufIndex)
{
	// Get float operand from line buffer
	double result = 0.0;
	double fraction = 0.0;
	int divisor = 1;
	int sign = 1;
	bool inFraction = false;
	
	while (isspace(lineBuffer[bufIndex])) bufIndex++;
	
	// Handle negative sign
	if (lineBuffer[bufIndex] == '-') {
		sign = -1;
		bufIndex++;
	}
	
	// Parse number
	while ((isdigit(lineBuffer[bufIndex]) || lineBuffer[bufIndex] == '.') && 
	       lineBuffer[bufIndex] != '\n') {
		if (lineBuffer[bufIndex] == '.') {
			inFraction = true;
			bufIndex++;
			continue;
		}
		
		if (inFraction) {
			fraction = fraction * 10 + (lineBuffer[bufIndex] - '0');
			divisor *= 10;
		} else {
			result = result * 10 + (lineBuffer[bufIndex] - '0');
		}
		bufIndex++;
	}
	
	result = result + fraction / divisor;
	return result * sign;
}

void Assemble::instrWrite()
{
	/* Write the assembled instruction listing into outputFile, aligning
	 * ucode fields and copying source lines for readability.
	 */
	int i, j; char ch;

	inputFile.seekg(0, ios::beg);

	outputFile << "\n line       object           ucode  source program\n\n";
	for (i = 1; i <= instrCnt; i++) {
		outputFile.width(4); outputFile << i << "    (";
		outputFile.width(2); outputFile << instrBuf[i].opcode;
		j = instrBuf[i].opcode;
		if (j == chkl || j == chkh || j == ldc || j == bgn ||
			j == ujp || j == call || j == fjp || j == tjp) {
			outputFile.width(5); outputFile << instrBuf[i].value1 << "     ";
		}
		else if (j == lod || j == str || j == lda || j == sym || j == proc) {
			outputFile.width(5); outputFile << instrBuf[i].value1;
			outputFile.width(5); outputFile << instrBuf[i].value2;
		}
		else outputFile << "          ";
		outputFile << ")     ";
		while ((ch = inputFile.get()) != '\n') outputFile.put(ch);
		outputFile.put('\n');
	}
	outputFile << "\n\n\n   ****    Result    ****\n\n\n";
}

void Assemble::assemble()
{
	/* Assemble the textual ucode in inputFile into instrBuf by parsing
	 * lines and extracting opcodes and operands. Performs backpatching of
	 * label references and writes a listing via instrWrite().
	 */
	int done = FALSE;
	int end = FALSE;
	int n;

	cout << " == Assembling ... ==" << '\n';
	while (!inputFile.eof() && !inputFile.fail() && !end) {
		instrCnt++; bufIndex = 0;
		inputFile.getline(lineBuffer, sizeof(lineBuffer));
		if (!isspace(lineBuffer[0])) {
			getLabel();
			labelProcess.insertLabel(label, instrCnt);
		}
		instrBuf[instrCnt].opcode = n = getOpcode();
		staticCnt[n]++;
		switch (n) {
		case chkl:
		case chkh:
		case ldc:
		case rd:
			instrBuf[instrCnt].value1 = getOperand();
			break;
		case ldf:
			instrBuf[instrCnt].fvalue = getFloatOperand(lineBuffer, bufIndex);
			break;
		case ldf_var:
		case stf:
			instrBuf[instrCnt].value1 = getOperand();
			instrBuf[instrCnt].value2 = getOperand();
			break;
		case lds: {
			while (isspace(lineBuffer[bufIndex])) bufIndex++;
			if (lineBuffer[bufIndex] == '"') {
				bufIndex++;
				char tempStr[256]; int tempIdx = 0;
				while (lineBuffer[bufIndex] != '"' && lineBuffer[bufIndex] != '\0') {
					if (lineBuffer[bufIndex] == '\\') {
						bufIndex++;
						switch(lineBuffer[bufIndex]) {
							case 'n': tempStr[tempIdx++] = '\n'; break;
							case 't': tempStr[tempIdx++] = '\t'; break;
							case 'r': tempStr[tempIdx++] = '\r'; break;
							case '\\': tempStr[tempIdx++] = '\\'; break;
							case '"': tempStr[tempIdx++] = '"'; break;
							case '0': tempStr[tempIdx++] = '\0'; break;
							default: tempStr[tempIdx++] = lineBuffer[bufIndex]; break;
						}
						bufIndex++;
					} else {
						tempStr[tempIdx++] = lineBuffer[bufIndex++];
					}
				}
				tempStr[tempIdx] = '\0';
				stringTable[stringCount] = new char[tempIdx + 1];
				strcpy(stringTable[stringCount], tempStr);
				instrBuf[instrCnt].value1 = stringCount;
				stringCount++;
			}
		}
		break;
		case lod:
		case str:
		case lda:
		case sym:
			instrBuf[instrCnt].value1 = getOperand();
			instrBuf[instrCnt].value2 = getOperand();
			break;
		case proc:
			instrBuf[instrCnt].value1 = getOperand();
			instrBuf[instrCnt].value2 = getOperand();
			instrBuf[instrCnt].value3 = getOperand();
			break;
		case bgn:
			instrBuf[instrCnt].value1 = getOperand();
			startAddr = instrCnt; done = TRUE; break;
		case ujp:
		case call:
		case fjp:
		case tjp:
			getLabel(); labelProcess.findLabel(label, instrCnt); break;
		case endop:
			if (done) end = TRUE; break;
		}
	}
	instrWrite();
}

Interpret::Interpret()
	: stack(STACKSIZE)
{
	arBase = 4;
	tcycle = 0;
	exeCount = 0;
}

int Interpret::findAddr(int n)
{
	int temp;

	if (!instrBuf[n].value1)
		errmsg("findAddr()", "Lexical level is zero ...");
	if (instrBuf[n].value2 < 1)
		errmsg("findAddr()", "Negative offset ...");
	for (temp = arBase; instrBuf[n].value1 != stack[temp + 3]; temp = stack[temp]) {
		if ((temp > STACKSIZE) || (temp < 0))
			cout << "Lexical level :  " << instrBuf[n].value1 << ' '
			<< "Offset        :  " << instrBuf[n].value2 << '\n';
	}

	return (temp + instrBuf[n].value2 + 3);
}

void Interpret::storeDouble(int addr, double value)
{
	// Store double at given address using two slots
	union {
		double d;
		int i[2];
	} converter;
	converter.d = value;
	stack[addr] = converter.i[0];
	stack[addr + 1] = converter.i[1];
}

double Interpret::loadDouble(int addr)
{
	// Load double from given address using two slots
	union {
		double d;
		int i[2];
	} converter;
	converter.i[0] = stack[addr];
	converter.i[1] = stack[addr + 1];
	return converter.d;
}

void Interpret::predefinedProc(int procIndex)
{
	static ifstream dataFile;
	static int readFirst = TRUE;

	//     char dataFileName[20];
	int data, temp;

	if (procIndex == READPROC)           // read
	{
		/*
		if (readFirst) {
		cout << "\nEnter Data File Name : ";
		cin >> dataFileName;
		dataFile.open(dataFileName, ios::in);
		if (dataFileName == NULL)
		errmsg("checkPredefined()", "Data file open error ...");
		readFirst = FALSE;
		}
		dataFile >> data;
		*/
		cin >> data;
		temp = stack.pop();
		stack[temp] = data;
		stack.spSet(stack.top() - 4);
	}
	else if (procIndex == WRITEPROC) {   // write
		// Pop type marker from stack
		temp = stack.pop();
		
		// Check what type of value this is based on marker
		// Note: Check specific markers first before checking high bit for strings
		if (temp == 0x40000000) {
			// It's a float marker - the actual float is on the stack
			double fval = stack.popDouble();
			cout << ' ' << fval;
			outputFile << ' ' << fval;
		} else if (temp == 0x30000000) {
			// It's a char marker - the actual char value is on the stack
			int charVal = stack.pop();
			// Print as character (only lower 8 bits)
			char ch = (char)(charVal & 0xFF);
			cout << ' ' << ch;
			outputFile << ' ' << ch;
		} else if (temp == 0x20000000) {
			// It's a bool marker - the actual bool value is on the stack
			int boolVal = stack.pop();
			// Print as "true" or "false"
			if (boolVal) {
				cout << " true";
				outputFile << " true";
			} else {
				cout << " false";
				outputFile << " false";
			}
		} else if (temp == 0x10000000) {
			// It's a struct marker - struct size and address are on the stack
			int structSize = stack.pop();
			int structAddr = stack.pop();
			// Print struct as { field1, field2, ... }
			cout << " {";
			outputFile << " {";
			for (int i = 0; i < structSize; i++) {
				if (i > 0) {
					cout << ',';
					outputFile << ',';
				}
				cout << ' ' << stack[structAddr + i];
				outputFile << ' ' << stack[structAddr + i];
			}
			cout << " }";
			outputFile << " }";
		} else if (temp == 0x50000000) {
			// It's a string variable marker (char array) - string length and address are on the stack
			int strLen = stack.pop();
			int strAddr = stack.pop();
			
			// Check if the first word at the address is a string literal pointer (high bit set)
			int firstWord = stack[strAddr];
			if (firstWord & 0x80000000) {
				// It's a string literal pointer - extract index and print
				int strIndex = firstWord & 0x7FFFFFFF;
				if (strIndex < stringCount) {
					cout << ' ' << stringTable[strIndex];
					outputFile << ' ' << stringTable[strIndex];
				}
			} else {
				// It's character data in memory - print as null-terminated string
				cout << " \"";
				outputFile << " \"";
				for (int i = 0; i < strLen; i++) {
					char ch = (char)(stack[strAddr + i] & 0xFF);
					if (ch == '\0') break; // Stop at null terminator
					cout << ch;
					outputFile << ch;
				}
				cout << '"';
				outputFile << '"';
			}
		} else if (temp == 0x60000000) {
			// It's a STRING_SPEC variable marker - buffer size and value/pointer are on the stack
			int bufSize = stack.pop();
			int value = stack.pop();
			
			// Check if it's a string literal index (high bit set) or memory address
			if (value & 0x80000000) {
				// It's a string literal - extract index and print
				int strIndex = value & 0x7FFFFFFF;
				if (strIndex < stringCount) {
					cout << ' ' << stringTable[strIndex];
					outputFile << ' ' << stringTable[strIndex];
				}
			} else {
				// It's a memory address - print as char array
				cout << " \"";
				outputFile << " \"";
				for (int i = 0; i < bufSize; i++) {
					char ch = (char)(stack[value + i] & 0xFF);
					if (ch == '\0') break; // Stop at null terminator
					cout << ch;
					outputFile << ch;
				}
				cout << '"';
				outputFile << '"';
			}
		} else if ((temp & 0x80000000) && ((temp & 0x7FFFFFFF) < 10000)) {
			// It's likely a string literal (high bit set AND reasonable index)
			// Check this AFTER checking specific markers
			// Use a reasonable upper bound (10000) to distinguish from negative numbers
			int strIndex = temp & 0x7FFFFFFF;
			if (strIndex < stringCount) {
				cout << ' ' << stringTable[strIndex];
				outputFile << ' ' << stringTable[strIndex];
			}
		} else {
			// Regular integer (no marker) - treat as signed integer
			int signedValue = (int)temp;  // Cast to signed int to handle negative numbers
			cout << ' ' << signedValue;
			outputFile << ' ' << signedValue;
		}
		stack.spSet(stack.top() - 4);
	}
	else if (procIndex == LFPROC) {    // lf : line feed
		outputFile.put('\n');
		cout << "\n";
	}
	else if (procIndex == STRLENPROC) {  // strlen(str) - returns length of null-terminated string
		// Pop address of string from stack
		int strAddr = stack.pop();
		
		// Check if the first word is a string literal pointer (high bit set)
		int firstWord = stack[strAddr];
		int length = 0;
		
		if (firstWord & 0x80000000) {
			// It's a string literal pointer - get string from string table
			int strIndex = firstWord & 0x7FFFFFFF;
			if (strIndex < stringCount) {
				length = strlen(stringTable[strIndex]);
			}
		} else {
			// It's character data in memory - count until null terminator
			while (length < 10000) {  // Safety limit
				int charVal = stack[strAddr + length];
				if ((charVal & 0xFF) == 0) break;  // Found null terminator
				length++;
			}
		}
		
		// Push result (length) onto stack
		stack.push(length);
	}
	else if (procIndex == STRCPYPROC) {  // strcpy(dest, src) - copies src to dest
		// Pop source address then destination address (reverse order of call)
		int srcAddr = stack.pop();
		int destAddr = stack.pop();
		
		// Check if source is a string literal pointer (high bit set)
		int firstWord = stack[srcAddr];
		
		if (firstWord & 0x80000000) {
			// Source is a string literal - get from string table and copy to dest
			int strIndex = firstWord & 0x7FFFFFFF;
			if (strIndex < stringCount) {
				const char* srcStr = stringTable[strIndex];
				int i = 0;
				while (srcStr[i] != '\0' && i < 10000) {
					stack[destAddr + i] = (int)srcStr[i];
					i++;
				}
				stack[destAddr + i] = 0;  // Null terminator
			}
		} else {
			// Source is character data in memory - direct copy
			int i = 0;
			while (i < 10000) {  // Safety limit
				int charVal = stack[srcAddr + i];
				stack[destAddr + i] = charVal;
				if ((charVal & 0xFF) == 0) break;  // Copied null terminator, done
				i++;
			}
		}
		
		// strcpy returns the destination pointer
		stack.push(destAddr);
	}
	else if (procIndex == STRCMPPROC) {  // strcmp(s1, s2) - compares two strings
		// Pop second string address then first string address
		int s2Addr = stack.pop();
		int s1Addr = stack.pop();
		
		// Check if either string is a literal pointer
		int s1FirstWord = stack[s1Addr];
		int s2FirstWord = stack[s2Addr];
		
		const char* s1Str = NULL;
		const char* s2Str = NULL;
		char s1Buf[10001], s2Buf[10001];
		
		// Get s1 string content
		if (s1FirstWord & 0x80000000) {
			int strIndex = s1FirstWord & 0x7FFFFFFF;
			if (strIndex < stringCount) {
				s1Str = stringTable[strIndex];
			}
		} else {
			// Copy from memory to buffer
			int i = 0;
			while (i < 10000) {
				s1Buf[i] = (char)(stack[s1Addr + i] & 0xFF);
				if (s1Buf[i] == '\0') break;
				i++;
			}
			s1Buf[i] = '\0';
			s1Str = s1Buf;
		}
		
		// Get s2 string content
		if (s2FirstWord & 0x80000000) {
			int strIndex = s2FirstWord & 0x7FFFFFFF;
			if (strIndex < stringCount) {
				s2Str = stringTable[strIndex];
			}
		} else {
			// Copy from memory to buffer
			int i = 0;
			while (i < 10000) {
				s2Buf[i] = (char)(stack[s2Addr + i] & 0xFF);
				if (s2Buf[i] == '\0') break;
				i++;
			}
			s2Buf[i] = '\0';
			s2Str = s2Buf;
		}
		
		// Compare the strings
		int result = 0;
		if (s1Str && s2Str) {
			int cmpResult = strcmp(s1Str, s2Str);
			if (cmpResult < 0) result = -1;
			else if (cmpResult > 0) result = 1;
			// else result = 0 (already set)
		}
		
		// Push result: -1 if s1 < s2, 0 if equal, 1 if s1 > s2
		stack.push(result);
	}
	else if (procIndex == SIZEOFPROC) {  // sizeof - size is already on stack (computed at compile time)
		// The compiler pushes the size as a constant, so nothing to do here
		// Size value is already on the stack from the ldc instruction
	}
}

void Interpret::statistic()
{
	int i, opcode;

	outputFile << "\n\n   **********************\n\n";
	outputFile << "\n\n\n                 " << "#### Statistics ####\n";
	outputFile << "\n\n    ****  Static Instruction Counts  ****\n\n\n";
	for (i = 0, opcode = notop; opcode <= none; opcode++) {
		if (staticCnt[opcode] != 0) {
			outputFile.width(5);
			outputFile.setf(ios::left, ios::adjustfield);
			outputFile << opcodeName[opcode] << "  =  ";
			outputFile.width(5);
			outputFile.setf(ios::left, ios::adjustfield);
			outputFile << staticCnt[opcode] << "   ";
			i++;
			if (i % 4 == 0) outputFile.put('\n');
		}
	}
	outputFile << "\n\n\n  ****  Dynamic instruction counts  ****\n\n\n";
	for (i = 0, opcode = notop; opcode <= none; opcode++) {
		if (dynamicCnt[opcode] != 0) {
			outputFile.width(5);
			outputFile.setf(ios::left, ios::adjustfield);
			outputFile << opcodeName[opcode] << "  =  ";
			outputFile.width(8);
			outputFile.setf(ios::left, ios::adjustfield);
			outputFile << dynamicCnt[opcode] << "  ";
			i++;
			if (i % 4 == 0) outputFile << "\n";
		}
	}
	outputFile << "\n\n Executable instruction count  =   " << exeCount;
	outputFile << "\n\n Total execution cycle         =   " << tcycle;
	outputFile << "\n";
}

void Interpret::execute(int startAddr)
{
	int parms;
	int temp, temp1;
	int pc;
	//	 int returnAddress;

	pc = startAddr;
	cout << " == Executing ...  ==\n";
	cout << " == Result         ==\n";
	while (pc >= 0)
	{
		dynamicCnt[instrBuf[pc].opcode]++;
		if (executable[instrBuf[pc].opcode]) exeCount++;
		tcycle += opcodeCycle[instrBuf[pc].opcode];
		switch (instrBuf[pc].opcode)
		{
		case notop:
			stack.push(!stack.pop());
			break;
		case neg:
			stack.push(-stack.pop());
			break;
		case add:
			stack.push(stack.pop() + stack.pop());
			break;
		case divop:
			temp = stack.pop();
			if (temp == 0) errmsg("execute()", "Divide by Zero ...");
			stack.push(stack.pop() / temp);
			break;
		case sub:
			temp = stack.pop();
			stack.push(stack.pop() - temp);
			break;
		case mult:
			stack.push(stack.pop()*stack.pop());
			break;
		case modop:
			temp = stack.pop();
			stack.push(stack.pop() % temp);
			break;
		case andop:
			stack.push(stack.pop() & stack.pop());
			break;
		case orop:
			stack.push(stack.pop() | stack.pop());
			break;
		case gt:
			temp = stack.pop();
			stack.push(stack.pop()>temp);
			break;
		case lt:
			temp = stack.pop();
			stack.push(stack.pop()<temp);
			break;
		case ge:
			temp = stack.pop();
			stack.push(stack.pop() >= temp);
			break;
		case le:
			temp = stack.pop();
			stack.push(stack.pop() <= temp);
			break;
		case eq:
			temp = stack.pop();
			stack.push(stack.pop() == temp);
			break;
		case ne:
			temp = stack.pop();
			stack.push(stack.pop() != temp);
			break;
		case swp:
			temp = stack.pop();
			temp1 = stack.pop();
			stack.push(temp);
			stack.push(temp1);
			break;
		case lod:
			stack.push(stack[findAddr(pc)]);
			break;
		case ldc:
			stack.push(instrBuf[pc].value1);
			break;
		case lda:
			stack.push(findAddr(pc));
			break;
		case str:
			stack[findAddr(pc)] = stack.pop();
			break;
		case ldi:
			if ((stack.top() <= 0) || (stack.top() > STACKSIZE))
				errmsg("execute()", "Illegal ldi instruction ...");
			temp = stack.pop();
			stack.push(temp);
			stack[stack.top()] = stack[temp];
			break;
		case sti:
			temp = stack.pop();
			stack[stack.pop()] = temp;
			break;
		case ujp:
			pc = instrBuf[pc].value1 - 1;
			break;
		case tjp:
			if (stack.pop()) pc = instrBuf[pc].value1 - 1;
			break;
		case fjp:
			if (!stack.pop()) pc = instrBuf[pc].value1 - 1;
			break;
		case chkh:
			temp = stack.pop();
			if (temp > instrBuf[pc].value1)
				errmsg("execute()", "High check failed...");
			stack.push(temp);
			break;
		case chkl:
			temp = stack.pop();
			if (temp < instrBuf[pc].value1)
				errmsg("execute()", "Low check failed...");
			stack.push(temp);
			break;
		case ldp:
			parms = stack.top() + 1;		// save sp
			stack.spSet(stack.top() + 4);   // set a frame
			break;
		case call:
			if ((temp = instrBuf[pc].value1) < 0) predefinedProc(temp);
			else {
				stack[parms + 2] = pc + 1;
				stack[parms + 1] = arBase;
				arBase = parms;
				pc = instrBuf[pc].value1 - 1;
			}
			break;
		case retv:
			temp = stack.pop();
		case ret:
			stack.spSet(arBase - 1);
			if (instrBuf[pc].opcode == retv)
				stack.push(temp);
			pc = stack[arBase + 2] - 1;
			arBase = stack[arBase + 1];
			break;
			/*
			case stp:
			returnAddress = stack[arBase+2] - 1;
			stack.spSet(arBase - 1);
			arBase = stack[arBase + 1];
			break;
			case ret:
			pc = returnAddress;
			break;
			*/
		case proc:
			// value 1: (size of paras + size of local vars)
			// value 2: block number(base)
			// value 3: static level => lexical level (static chain)
			stack.spSet(arBase + instrBuf[pc].value1 + 3);
			stack[arBase + 3] = instrBuf[pc].value2;
			for (temp = stack[arBase + 1]; stack[temp + 3] !=
				instrBuf[pc].value3 - 1; temp = stack[temp]);
			stack[arBase] = temp;
			break;
		case endop:
			pc = -2;
			break;
		case bgn:
			stack.spSet(stack.top() + instrBuf[pc].value1);
			break;
			/*
			case ones:
			temp = stack.pop();
			stack.push(~temp);
			break;
			*/
		case nop:
		case sym:
			break;
			/* augmented operation code */
		case incop:
			temp = stack.pop();
			stack.push(++temp);
			break;
		case decop:
			temp = stack.pop();
			stack.push(--temp);
			break;
		case dupl:
			temp = stack.pop();
			stack.push(temp);
			stack.push(temp);
			break;
		case dump:
			stack.dump();
			break;
		// Float operations
		case ldf:  // Load float constant
			stack.pushDouble(instrBuf[pc].fvalue);
			break;
		case ldf_var:  // Load float variable
			{
				int addr = findAddr(pc);
				double fval = loadDouble(addr);
				stack.pushDouble(fval);
			}
			break;
		case stf:  // Store float
			{
				int addr = findAddr(pc);
				double fval = stack.popDouble();
				storeDouble(addr, fval);
			}
			break;
		case addf:  // Add floats
			{
				double b = stack.popDouble();
				double a = stack.popDouble();
				stack.pushDouble(a + b);
			}
			break;
		case subf:  // Subtract floats
			{
				double b = stack.popDouble();
				double a = stack.popDouble();
				stack.pushDouble(a - b);
			}
			break;
		case multf:  // Multiply floats
			{
				double b = stack.popDouble();
				double a = stack.popDouble();
				stack.pushDouble(a * b);
			}
			break;
		case divf:  // Divide floats
			{
				double b = stack.popDouble();
				double a = stack.popDouble();
				if (b == 0.0) errmsg("execute()", "Float divide by zero...");
				stack.pushDouble(a / b);
			}
			break;
		case gtf:  // Greater than (float)
			{
				double b = stack.popDouble();
				double a = stack.popDouble();
				stack.push(a > b ? 1 : 0);
			}
			break;
		case ltf:  // Less than (float)
			{
				double b = stack.popDouble();
				double a = stack.popDouble();
				stack.push(a < b ? 1 : 0);
			}
			break;
		case gef:  // Greater or equal (float)
			{
				double b = stack.popDouble();
				double a = stack.popDouble();
				stack.push(a >= b ? 1 : 0);
			}
			break;
		case lef:  // Less or equal (float)
			{
				double b = stack.popDouble();
				double a = stack.popDouble();
				stack.push(a <= b ? 1 : 0);
			}
			break;
		case eqf:  // Equal (float)
			{
				double b = stack.popDouble();
				double a = stack.popDouble();
				stack.push(a == b ? 1 : 0);
			}
			break;
		case nef:  // Not equal (float)
			{
				double b = stack.popDouble();
				double a = stack.popDouble();
				stack.push(a != b ? 1 : 0);
			}
			break;
		case i2f:  // Integer to float conversion
			{
				int ival = stack.pop();
				stack.pushDouble((double)ival);
			}
			break;
		case f2i:  // Float to integer conversion
			{
				double fval = stack.popDouble();
				stack.push((int)fval);
			}
			break;
		case lds:  // Load string - push string table index
			stack.push(instrBuf[pc].value1 | 0x80000000); // Set high bit as string marker
			break;
		case rd:  // Typed read instruction
			{
				int typeCode = instrBuf[pc].value1;
				int addr = stack.pop();  // Pop address from stack
				
				if (typeCode == 0) {
					// INT: read integer
					// cin >> automatically skips leading whitespace and stops at non-digit
					int data;
					if (cin >> data) {
						stack[addr] = data;
					} else {
						cin.clear();
						// Skip bad input
						cin.ignore(1000, ' ');
						if (cin.peek() == '\n') cin.ignore();
						stack[addr] = 0;
					}
				}
				else if (typeCode == 1) {
					// FLOAT: read double (2 words)
					// cin >> automatically skips leading whitespace
					double data;
					if (cin >> data) {
						// Store as double (2 words)
						union {
							double d;
							int i[2];
						} converter;
						converter.d = data;
						stack[addr] = converter.i[0];
						stack[addr + 1] = converter.i[1];
					} else {
						cin.clear();
						// Skip bad input
						cin.ignore(1000, ' ');
						if (cin.peek() == '\n') cin.ignore();
						stack[addr] = 0;
						stack[addr + 1] = 0;
					}
				}
				else if (typeCode == 2) {
					// STRING: read entire line (up to newline)
					// Skip any leading whitespace except newline
					while (cin.peek() == ' ' || cin.peek() == '\t') {
						cin.ignore();
					}
					// If there's a newline, skip it and read next line
					if (cin.peek() == '\n') {
						cin.ignore();
					}
					string line;
					getline(cin, line);
					// Store string in stack memory
					int maxLen = 255;  // Max string length
					int len = (line.length() < maxLen) ? line.length() : maxLen;
					for (int i = 0; i < len; i++) {
						// Store character as int (1 byte per word for simplicity)
						stack[addr + i] = (int)(unsigned char)line[i];
					}
					stack[addr + len] = 0; // Null terminator
				}
				else if (typeCode == 3) {
					// CHAR: read single character
					// Skip whitespace but allow reading the character
					char ch;
					// Skip leading whitespace (spaces, tabs) but not newline
					while (cin.peek() == ' ' || cin.peek() == '\t') {
						cin.ignore();
					}
					if (cin >> ch) {
						stack[addr] = (int)(unsigned char)ch;
					} else {
						cin.clear();
						// Skip bad input
						cin.ignore(1000, ' ');
						if (cin.peek() == '\n') cin.ignore();
						stack[addr] = 0;
					}
				}
				else if (typeCode == 4) {
					// BOOL: read true/false or 1/0
					// cin >> automatically skips leading whitespace
					string input;
					if (cin >> input) {
						// Convert to lowercase for case-insensitive comparison
						for (size_t i = 0; i < input.length(); i++) {
							input[i] = tolower(input[i]);
						}
						if (input == "true" || input == "1") {
							stack[addr] = 1;
						} else if (input == "false" || input == "0") {
							stack[addr] = 0;
						} else {
							stack[addr] = 0; // Default to false on parse error
						}
					} else {
						cin.clear();
						// Skip bad input
						cin.ignore(1000, ' ');
						if (cin.peek() == '\n') cin.ignore();
						stack[addr] = 0;
					}
				}
			}
			break;
		}
		pc++;
	}
	cout << '\n';
	statistic();
}

int main(int argc, char* argv[])
{

	Assemble sourceProgram;
	Interpret binaryProgram;

	if (argc != 2) errmsg("main()", "Wrong number of arguments");

	inputFile.open(argv[1], ios::in);
	if (!inputFile) errmsg("cannot open input file", argv[1]);

	outputFile.open(strcat(strtok(argv[1], "."), ".lst"), ios::out);
	if (!outputFile) errmsg("cannot open output file", argv[1]) ;

	sourceProgram.assemble();
	binaryProgram.execute(sourceProgram.startAddr);

	inputFile.close();
	outputFile.close();

	return 0;
}
