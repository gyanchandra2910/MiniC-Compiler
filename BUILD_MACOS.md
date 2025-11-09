# Building MiniC Compiler on macOS

## Prerequisites

Install required tools using Homebrew:
```bash
brew install flex bison
```

## Building Steps

1. **Build the Compiler (minic)**
```bash
cd src/icg
make clean
make
cd ../..
cp src/icg/minic ./minic
chmod +x minic
```

2. **Build the Ucode Interpreter (ucodei)**
```bash
cd src/ucode
g++ -o ucodei ucodei.cpp -w
cd ../..
cp src/ucode/ucodei ./ucodei
chmod +x ucodei
```

3. **Fix Permission Issues (if needed)**
If you get "operation not permitted" error:
```bash
# Remove quarantine attribute
xattr -d com.apple.quarantine minic
xattr -d com.apple.quarantine ucodei

# Ensure executables have proper permissions
chmod +x minic
chmod +x ucodei
```

## Testing

```bash
# Compile a test file
./minic test/factorial.mc test/factorial.uco

# Run the compiled code
./ucodei test/factorial.uco
```

## Troubleshooting

- **"library 'fl' not found"**: The Makefile should automatically use `-ll` on macOS. If not, manually edit `src/icg/Makefile` and change `-lfl` to `-ll`.

- **"operation not permitted"**: This is usually a macOS quarantine issue. Use `xattr -d com.apple.quarantine <filename>` to fix it.

- **"exec format error"**: You might have a Linux binary. Rebuild using the steps above.
