# MiniC Compiler

A fully-featured C-subset compiler that translates MiniC source code into ucode intermediate language and executes it on a custom stack-based virtual machine.

## Features

- **Complete Type System**: `int`, `float`, `char`, `bool`, arrays, pointers, structs, enums
- **Control Flow**: `if-else`, `while`, `for`, `return`
- **Operators**: Arithmetic (`+`, `-`, `*`, `/`, `%`), relational (`<`, `>`, `<=`, `>=`, `==`, `!=`), logical (`&&`, `||`, `!`), bitwise (`&`, `|`, `^`, `~`, `<<`, `>>`), assignment, compound assignments (`+=`, `-=`, etc.)
- **Pointer Operations**: Dereference (`*`), address-of (`&`), arrow (`->`)
- **Built-in Functions**: 
  - `read()` - Typed input (int, float, char)
  - `write()` - Typed output (supports negative numbers, floats, chars, bools, strings, structs)
  - `lf()` - Line feed
  - `strlen()` - String length
  - `strcpy()` - String copy
  - `strcmp()` - String comparison
  - `sizeof()` - Compile-time size computation (returns bytes)
- **Advanced Features**: 
  - String literals with proper storage
  - Struct member access (`.` and `->`)
  - Multi-dimensional arrays
  - Type casting
  - Compile-time `sizeof` evaluation

## Quick Start

### Build

```bash
# Build lexer
cd src/lex
make

# Build parser
cd ../parser
make

# Build code generator
cd ../icg
make

# Build VM
cd ../ucode
make
```

### Run Example

```bash
# Compile a MiniC program
cd src/icg
./minic ../../test/test_all_features.mc

# Execute the generated ucode
cd ../ucode
./ucodei ../../test/test_all_features.uco
```

**Example Input (`test_all_features.mc`):**
```c
void main() {
    int x;
    char s[10];
    
    x = -100;
    write(-100);
    write(" Negative: ");
    write(x);
    lf();
    
    write("sizeof(x) = ");
    write(sizeof(x));
    write(", sizeof(s) = ");
    write(sizeof(s));
    lf();
    
    strcpy(s, "Test");
    write("strlen(s) = ");
    write(strlen(s));
    lf();
}
```

**Output:**
```
 -100 Negative:  -100
sizeof(x) =  4, sizeof(s) =  10
strlen(s) =  4
```

## Directory Structure

```
MiniC-Compiler/
├── src/
│   ├── lex/              # Lexical analyzer (standalone)
│   ├── parser/           # Syntax analyzer + AST generator
│   ├── icg/              # Intermediate code generator (main compiler)
│   └── ucode/            # Virtual machine interpreter
├── test/                 # Test programs (.mc source, .uco bytecode, .ast/.lst outputs)
├── image/                # Documentation images
├── README.md             # This file
├── FEATURES.md           # Detailed feature documentation
├── IMPLEMENTATION_GUIDE.txt  # Implementation notes
└── setup.sh              # Build script
```

## Compiler Pipeline

The MiniC compiler follows a classic multi-stage architecture:

```
MiniC Source (.mc)
    ↓
[1. Lexical Analysis] → Tokens
    ↓
[2. Syntax Analysis] → Parse Tree
    ↓
[3. Semantic Analysis] → Annotated AST
    ↓
[4. Code Generation] → Ucode (.uco)
    ↓
[5. Virtual Machine] → Execution
```

---

### Stage 1: Lexical Analysis
**Location:** `src/lex/` (standalone) or integrated into `src/icg/scanner.l`

**Input:** MiniC source code (`.mc` file)  
**Output:** Token stream

**Key Files:**
- `scanner.l` - Flex lexer specification

**Token Categories:**
- **Keywords**: `int`, `float`, `char`, `void`, `if`, `else`, `while`, `for`, `return`, `struct`, `enum`, `sizeof`
- **Identifiers**: `[a-zA-Z_][a-zA-Z0-9_]*`
- **Literals**: 
  - Integer: `123`, `0x1A`, `0b1010`
  - Float: `3.14`, `1.0e-5`
  - Char: `'a'`, `'\n'`
  - String: `"Hello World"`
- **Operators**: `+`, `-`, `*`, `/`, `%`, `==`, `!=`, `<`, `>`, `<=`, `>=`, `&&`, `||`, `!`, `&`, `|`, `^`, `~`, `<<`, `>>`, `=`, `+=`, `-=`, etc.
- **Delimiters**: `(`, `)`, `{`, `}`, `[`, `]`, `;`, `,`, `.`, `->`

**Example Transformation:**
```c
int x = 42;
```
↓
```
[KEYWORD: int] [IDENTIFIER: x] [ASSIGN: =] [INTEGER: 42] [SEMICOLON: ;]
```

---

### Stage 2: Syntax Analysis (Parsing)
**Location:** `src/parser/` (standalone) or `src/icg/minic.y`

**Input:** Token stream  
**Output:** Abstract Syntax Tree (AST) + `.ast` file

**Key Files:**
- `minic.y` - Bison parser specification (LALR grammar)
- `parser.h` - AST node structures

**Grammar Highlights:**
```
program         : decl_list
decl_list       : decl_list decl | decl
decl            : var_decl | func_decl | struct_decl | enum_decl
func_decl       : type_spec IDENT '(' params ')' compound_stmt
stmt            : if_stmt | while_stmt | for_stmt | return_stmt | expr_stmt
expr            : assign_expr | logical_or_expr
assign_expr     : unary_expr ASSIGN expr
unary_expr      : postfix_expr | STAR unary_expr | AMPERSAND unary_expr | SIZEOF '(' type_spec ')'
```

**AST Node Structure:**
```c
typedef struct ASTNode {
    NodeType type;              // DECL, STMT, EXPR, etc.
    union {
        struct { /* declaration fields */ };
        struct { /* statement fields */ };
        struct { /* expression fields */ };
    };
    struct ASTNode* left;
    struct ASTNode* right;
    int lineNumber;
} ASTNode;
```

**Example Transformation:**
```c
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}
```
↓
```
FUNC_DECL
├── type: INT
├── name: "factorial"
├── params: [PARAM(INT, "n")]
└── body: COMPOUND_STMT
    ├── IF_STMT
    │   ├── condition: LE(VAR("n"), CONST(1))
    │   └── then: RETURN(CONST(1))
    └── RETURN
        └── MUL(VAR("n"), CALL("factorial", SUB(VAR("n"), CONST(1))))
```

**Output:** `.ast` file with tree visualization

---

### Stage 3: Semantic Analysis + Code Generation
**Location:** `src/icg/`

**Input:** AST  
**Output:** Ucode bytecode (`.uco` file) + Symbol table listing (`.lst`)

**Key Files:**
- `icg.c` / `icg.h` - Main code generator
- `table.c` / `table.h` - Symbol table management
- `parser.c` / `parser.h` - AST traversal utilities

**Symbol Table Structure:**
```c
typedef struct SymbolTable {
    char* name;
    typeSpecifier type;           // INT_SPEC, FLOAT_SPEC, CHAR_SPEC, etc.
    int width;                    // Size in VM words
    int offset;                   // Stack/memory offset
    int level;                    // Nesting depth
    SymbolTable* structInfo;      // For struct types
    struct SymbolTable* next;
} SymbolTable;
```

**Key Data Structures:**

1. **Type System** (`table.h`):
```c
typedef enum {
    INT_SPEC, FLOAT_SPEC, CHAR_SPEC, BOOL_SPEC, 
    VOID_SPEC, STRUCT_SPEC, ENUM_SPEC, ARRAY_SPEC, PTR_SPEC
} typeSpecifier;

#define SIZEOF_INT 4
#define SIZEOF_FLOAT 4
#define SIZEOF_CHAR 1
#define SIZEOF_BOOL 4
#define SIZEOF_POINTER 8
```

2. **String Table** (Global array):
   - Stores string literals with unique IDs
   - Format: `{ id, "content", length }`
   - Used for write() and strcmp/strcpy with literals

3. **Label Management**:
   - Each function gets a unique label (positive integers)
   - Predefined functions use negative labels:
     - `READPROC = -1`
     - `WRITEPROC = -2`
     - `LFPROC = -3`
     - `STRLENPROC = -4`
     - `STRCPYPROC = -5`
     - `STRCMPPROC = -6`
     - `SIZEOFPROC = -7`

**Code Generation Examples:**

#### Example 1: Variable Declaration
```c
int x = 42;
```
↓
```
    ldc 42          ; Load constant 42
    str 0 1         ; Store at offset 1, level 0
```

#### Example 2: Arithmetic Expression
```c
z = x + y * 2;
```
↓
```
    lod 0 1         ; Load x (offset 1)
    lod 0 2         ; Load y (offset 2)
    ldc 2           ; Load constant 2
    muli            ; Multiply
    addi            ; Add
    str 0 3         ; Store to z (offset 3)
```

#### Example 3: String Operations
```c
char s[20];
strcpy(s, "Hello");
write(strlen(s));
```
↓
```
    lda 0 1         ; Load address of s
    ldc 0           ; String literal ID for "Hello" (marked 0x80000000)
    call -5         ; Call STRCPYPROC
    
    lda 0 1         ; Load address of s
    call -4         ; Call STRLENPROC (returns length on stack)
    call -2         ; Call WRITEPROC
```

**String Literal Encoding:**
- Compiler stores strings in global `stringTable[]`
- Passes string ID with marker: `0x80000000 | string_id`
- VM decodes: `if (value & 0x80000000) { id = value & 0x7FFFFFFF; ... }`

#### Example 4: Struct Member Access
```c
struct Point { int x; int y; };
struct Point p;
p.x = 10;
```
↓
```
    lda 0 1         ; Load address of p
    ldc 0           ; Offset of 'x' (0)
    addi            ; Compute &p.x
    ldc 10          ; Load 10
    sti             ; Store indirect
```

#### Example 5: Pointer Operations
```c
int x = 5;
int* ptr = &x;
*ptr = 10;
```
↓
```
    ldc 5           ; Load 5
    str 0 1         ; Store to x (offset 1)
    
    lda 0 1         ; Load address of x
    str 0 2         ; Store to ptr (offset 2)
    
    lod 0 2         ; Load ptr (address)
    ldc 10          ; Load 10
    sti             ; Store indirect (*ptr = 10)
```

#### Example 6: sizeof Operator (Compile-time)
```c
int size = sizeof(int);
char arr[10];
int arrSize = sizeof(arr);
```
↓
```
    ldc 4           ; sizeof(int) = 4 bytes (COMPILE-TIME!)
    str 0 1         ; Store to size
    
    ldc 10          ; sizeof(char[10]) = 10 bytes
    str 0 12        ; Store to arrSize
```
**Key Point:** `sizeof` is **NOT** a function call. The code generator computes size at compile-time and emits `ldc` (load constant).

**Type Handling:**
- **Integers**: Default type, uses `addi`, `muli`, `divi`, etc.
- **Floats**: VM uses 2-word representation internally
  - Marked with `0x40000000` for write()
  - Operations: `addf`, `mulf`, `divf`
  - sizeof(float) = 4 (logical size, not VM words)
- **Chars**: Single byte, marked with `0x30000000` for write()
- **Bools**: 4 bytes, marked with `0x20000000` for write()
- **Pointers**: 8 bytes (64-bit architecture)
- **Arrays**: Stored contiguously, size = element_size × length
- **Structs**: Fields stored sequentially, size = sum of field sizes

**Negative Number Fix:**
In `write()` implementation (VM), marker checks are ordered to prevent negative integers (e.g., `0xFFFFFFFF` = -1) from being misinterpreted as string literals:
```c
// Check specific markers FIRST
if (temp & 0x40000000) { /* float */ }
else if (temp & 0x30000000) { /* char */ }
else if ((temp & 0x80000000) && ((temp & 0x7FFFFFFF) < 10000)) { 
    /* String literal (small index) */ 
}
else {
    /* Regular integer (possibly negative) */
}
```

**Output Files:**
- `.uco` - Ucode bytecode (executable by VM)
- `.lst` - Symbol table listing with types, offsets, levels

---

### Stage 4: Ucode Instruction Set

**Ucode** is a stack-based intermediate language with ~50 instructions.

**Categories:**

1. **Stack Operations:**
   - `ldc <value>` - Load constant
   - `lod <level> <offset>` - Load variable (stack-relative)
   - `lda <level> <offset>` - Load address
   - `str <level> <offset>` - Store variable
   - `ldi` - Load indirect (dereference pointer)
   - `sti` - Store indirect

2. **Arithmetic:**
   - Integer: `addi`, `subi`, `muli`, `divi`, `modi`, `negi`
   - Float: `addf`, `subf`, `mulf`, `divf`, `negf`

3. **Comparison:**
   - Integer: `gti`, `gei`, `lti`, `lei`, `eqi`, `nei`
   - Float: `gtf`, `gef`, `ltf`, `lef`, `eqf`, `nef`

4. **Logical:**
   - `and`, `or`, `not`

5. **Bitwise:**
   - `band`, `bor`, `bxor`, `bnot`, `shl`, `shr`

6. **Control Flow:**
   - `ujp <label>` - Unconditional jump
   - `tjp <label>` - Jump if true
   - `fjp <label>` - Jump if false
   - `call <label>` - Function call
   - `ret` - Return from function
   - `retv` - Return with value

7. **I/O (Predefined):**
   - `call -1` - read()
   - `call -2` - write()
   - `call -3` - lf()
   - `call -4` - strlen()
   - `call -5` - strcpy()
   - `call -6` - strcmp()

8. **Special:**
   - `sym <level>` - Symbol table marker (debugging)
   - `nop` - No operation
   - `bgn` - Block begin
   - `end` - Block end

**Example: Full Function Compilation**

**Source:**
```c
int add(int a, int b) {
    return a + b;
}

void main() {
    int result;
    result = add(5, 10);
    write(result);
}
```

**Generated Ucode:**
```
          sym 1 3 2               ; Symbol table for 'add'
          lod 0 1                 ; Load 'a' (arg 1)
          lod 0 2                 ; Load 'b' (arg 2)
          addi                    ; Add
          retv                    ; Return with value
          end

          bgn
          sym 1 2 1               ; Symbol table for 'main'
          ldc 5                   ; Load 5
          ldc 10                  ; Load 10
          call 1                  ; Call function label 1 (add)
          str 0 1                 ; Store result
          lod 0 1                 ; Load result
          call -2                 ; Call WRITEPROC (write)
          call -3                 ; Call LFPROC (lf)
          end
```

---

### Stage 5: Virtual Machine (Interpreter)
**Location:** `src/ucode/ucodei.cpp`

**Input:** Ucode bytecode (`.uco`)  
**Output:** Program execution results

**VM Architecture:**

1. **Stack Machine:**
```cpp
int stack[STACKSIZE];           // Execution stack
int top;                        // Stack pointer
int pc;                         // Program counter
int base;                       // Current frame base pointer
```

2. **Memory:**
```cpp
int memory[MEMSIZE];            // Global/heap memory
```

3. **String Table:**
```cpp
struct StringEntry {
    int id;
    string content;
} stringTable[MAX_STRINGS];
```

4. **Instruction Buffer:**
```cpp
struct Instruction {
    Opcode op;
    int arg1, arg2;
} code[CODESIZE];
```

**Execution Cycle:**
```
LOOP:
    1. Fetch instruction at code[pc]
    2. Decode opcode and arguments
    3. Execute operation (update stack/memory/pc)
    4. Check for halt or error
    5. GOTO LOOP
```

**Key Operations:**

- **`ldc`**: `stack[++top] = arg1;`
- **`lod`**: `stack[++top] = stack[base - arg1 + arg2];`
- **`str`**: `stack[base - arg1 + arg2] = stack[top--];`
- **`addi`**: `stack[top-1] += stack[top]; top--;`
- **`call`**: Push return address, jump to label, set new base
- **`ret`**: Restore base, pop frame, return to caller

**Predefined Function Implementations:**

**`write()` (call -2):**
```cpp
void write() {
    int value = stack[top--];
    
    // Decode markers
    if (value & 0x40000000) {
        // Float (2-word representation)
        int lowerWord = stack[top--];
        double f = reconstructFloat(value, lowerWord);
        fprintf(output, " %.6lf", f);
    }
    else if (value & 0x30000000) {
        // Char
        char c = (char)(value & 0xFF);
        fprintf(output, "%c", c);
    }
    else if (value & 0x20000000) {
        // Bool
        fprintf(output, value & 1 ? "true" : "false");
    }
    else if ((value & 0x80000000) && ((value & 0x7FFFFFFF) < 10000)) {
        // String literal (small index < 10000)
        int strId = value & 0x7FFFFFFF;
        fprintf(output, "%s", stringTable[strId].content);
    }
    else {
        // Regular integer (possibly negative)
        fprintf(output, " %d", value);
    }
}
```

**`strlen()` (call -4):**
```cpp
void strlen_impl() {
    int addr = stack[top--];
    
    if (addr & 0x80000000) {
        // String literal
        int strId = addr & 0x7FFFFFFF;
        stack[++top] = stringTable[strId].content.length();
    }
    else {
        // Memory string
        int len = 0;
        while (memory[addr + len] != '\0') len++;
        stack[++top] = len;
    }
}
```

**`strcmp()` (call -6):**
```cpp
void strcmp_impl() {
    int addr2 = stack[top--];  // Second string
    int addr1 = stack[top--];  // First string
    
    string s1 = getString(addr1);
    string s2 = getString(addr2);
    
    int result = s1.compare(s2);
    if (result < 0) stack[++top] = -1;
    else if (result > 0) stack[++top] = 1;
    else stack[++top] = 0;
}
```

**Memory Layout Example:**
```
Stack (grows upward):
[... | local vars | args | return addr | saved base | ...]
      ^base                                           ^top

Memory (global data):
[global vars | string data | heap ...]
```

---

## Troubleshooting

### Common Issues Fixed

1. **Negative numbers display as blank in `write()`**
   - **Symptom:** `write(-1)` shows nothing or whitespace
   - **Cause:** Marker check `if (value & 0x80000000)` matched negative numbers
   - **Fix:** Reordered checks to distinguish string literals (small indices < 10000) from negative integers
   - **Location:** `src/ucode/ucodei.cpp`, lines 686-795

2. **`sizeof` returns word count instead of bytes**
   - **Symptom:** `sizeof(int)` returns 1 instead of 4
   - **Cause:** VM-centric size calculation (word count)
   - **Fix:** Added canonical type sizes (`SIZEOF_INT=4`, `SIZEOF_FLOAT=4`, `SIZEOF_CHAR=1`)
   - **Location:** `src/icg/table.h` (constants), `src/icg/icg.c` (computeSizeofInBytes)

3. **Float `sizeof` confusion**
   - **Symptom:** `sizeof(float)` might return 2 (VM words) instead of 4 (bytes)
   - **Cause:** VM stores floats as 2 words internally
   - **Fix:** Special case in `computeSizeofInBytes()` to return logical size (4)
   - **Location:** `src/icg/icg.c`, lines 1490-1533

4. **String functions missing**
   - **Symptom:** Compiler errors on `strlen()`, `strcpy()`, `strcmp()`
   - **Fix:** Implemented as predefined procedures (labels -4, -5, -6)
   - **Location:** `src/ucode/ucodei.cpp` (VM), `src/icg/icg.c` (codegen)

### Debugging Tips

- **View AST:** Check `.ast` file for syntax tree structure
- **Inspect Ucode:** Read `.uco` file to see generated bytecode
- **Symbol Table:** Check `.lst` file for variable offsets/types
- **VM Trace:** Add debug prints in `ucodei.cpp` to trace execution
- **Stack Dumps:** Print stack state at each instruction for debugging

### Build Errors

- **"lex.yy.c not found"**: Run `flex scanner.l` first
- **"minic.tab.c not found"**: Run `bison -d minic.y` first
- **Undefined symbols**: Ensure all stages are built (`make` in each directory)

---

## Test Suite

The `test/` directory contains comprehensive test programs:

### Core Tests
- `test_all_features.mc` - Combined test of all major features
- `test_sizeof_complete.mc` - sizeof operator with all types
- `test_string_functions.mc` - strlen, strcpy, strcmp
- `test_float_complete.mc` - Float arithmetic and display
- `test_struct.mc` - Struct declaration, member access
- `test_pointer.mc` - Pointer operations and dereferencing
- `test_bool.mc` - Boolean type and operations
- `test_char.mc` - Character type and operations
- `test_complete_types.mc` - All type system features

### Algorithm Tests
- `bubble.mc` - Bubble sort implementation
- `factorial.mc` - Recursive factorial
- `selection_sort.mc` - Selection sort
- `pal.mc` - Palindrome checker

### Running Tests
```bash
# Compile and run a test
cd src/icg
./minic ../../test/factorial.mc
cd ../ucode
./ucodei ../../test/factorial.uco

# Or use the test script (if available)
./run_tests.sh
```

---

## Implementation Notes

### Key Design Decisions

1. **Compile-time `sizeof`:**
   - Computed during code generation, emits `ldc` instruction
   - Zero runtime overhead
   - Ensures type safety at compile time

2. **Typed `write()`:**
   - Uses marker bits to encode type information
   - Single function handles all types (polymorphic)
   - Markers: 0x80000000 (string), 0x40000000 (float), 0x30000000 (char), 0x20000000 (bool)

3. **String Storage:**
   - Literals stored in global `stringTable[]`
   - Runtime strings (arrays) stored in memory
   - Dual representation handled transparently in string functions

4. **Symbol Table:**
   - Hierarchical (supports nested scopes)
   - Level-based addressing (like Pascal)
   - Struct members stored as separate symbol table

5. **Stack-based VM:**
   - Simple execution model
   - Efficient for function calls and local variables
   - Supports recursion naturally

### Performance Characteristics

- **Compile Time:** O(n) where n = lines of code (single-pass with symbol table)
- **VM Execution:** O(instructions) - direct interpretation, no JIT
- **Memory Usage:** Stack size = 10000, Memory = 10000 (configurable)

---

## Limitations

- No dynamic memory allocation (`malloc`/`free`)
- No preprocessor (`#include`, `#define`)
- No function pointers
- Limited standard library (only built-in functions)
- No multi-file compilation
- No optimization passes
- String operations assume null-terminated C-style strings

---

## Contributing

Contributions are welcome! Areas for improvement:

1. **Optimization:** Add constant folding, dead code elimination
2. **Standard Library:** Implement more string functions (strcat, strncpy, etc.)
3. **Error Handling:** Better error messages with line numbers
4. **Debugging:** Add breakpoint support, step execution
5. **Extensions:** Add `switch`, `do-while`, ternary operator
6. **Testing:** More comprehensive test suite with edge cases

### Development Workflow

1. Fork the repository
2. Create feature branch: `git checkout -b feature/my-feature`
3. Make changes and test thoroughly
4. Commit with descriptive messages
5. Submit pull request with documentation

---

## References

- **Flex/Bison:** [GNU Flex Manual](https://www.gnu.org/software/flex/), [GNU Bison Manual](https://www.gnu.org/software/bison/)
- **Compiler Design:** "Compilers: Principles, Techniques, and Tools" (Dragon Book)
- **Stack Machines:** "Virtual Machines" by Smith & Nair
- **Ucode Specification:** See `IMPLEMENTATION_GUIDE.txt`

---

## License

This project is for educational purposes. See individual source files for license information.

---

## Acknowledgments

Built as part of a compiler construction course. Special thanks to the original MiniC specification authors and the open-source compiler community.

---

**Version:** 2.0  
**Last Updated:** 2024  
**Maintainer:** See git history for contributors
