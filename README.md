# Compiler Construction Project — Phases 1, 2, 3 & 4

**Group Name:** COMPILER_GROUP_ONE  
**Implementation Language:** C++17  
**Build System:** CMake / Makefile / build.bat  
**Phase 4 Deadline:** December 6, 2026 (Week 7)  

---

## Overview
This repository contains the multi-phase compiler implementation for the class mini-language.
- **Phase 1 (Completed):** Modular lexical analyzer (scanner) with line/column tracking, comment stripping, and token generation.
- **Phase 2 (Completed):** Recursive-descent syntax analyzer (parser) with operator precedence climbing, panic-mode syntax recovery, and AST visualizer.
- **Phase 3 (Completed):** Scoped Symbol Table, static type checking, control flow validation, and Three-Address Code (TAC) Intermediate Representation (IR).
- **Phase 4 (Active):** x86-64 Code Generator translating TAC IR into native assembly with register allocation, 16-byte aligned stack frames, ABI function calls (Win64 & SysV64), and C runtime I/O (`printf`/`scanf`).

---

## Team Contributions & Commit Ownership (Phase 4: Code Generation)

| Index Number(Github Username) | Member Name | Branch | Assigned Component | Key Files |
| :--- | :--- | :--- | :--- | :--- |
| **PS/CSC/23/0302(RobertPayne07)** | Payne Vincent Robert *(Repo Admin)* | `phase4/0302-cli-build` | CLI Integration (`--asm`, `-o`, ABI flags) & Build Scripts | `src/main.cpp`, `CMakeLists.txt`, `Makefile`, `build.bat` |
| **PS/CSC/23/0291(trapforever)** | Ernest Amoako Agyemang | `phase4/0291-asm-emitter` | Target Assembly Emitter & Section Builder | `include/AsmEmitter.h`, `src/AsmEmitter.cpp` |
| **PS/CSC/23/0292(yassinalhassan-pixel)** | Yassin Alhassan | `phase4/0292-reg-allocator` | Register Allocator & Descriptor Table | `include/RegisterAllocator.h`, `src/RegisterAllocator.cpp` |
| **PS/CSC/23/0293(Cypher563k)** | Mohammed Abdul Hamid | `phase4/0293-stack-frame` | Stack Frame & Activation Record Manager | `include/StackFrame.h`, `src/StackFrame.cpp` |
| **PS/CSC/23/0294(Jerryadongo)** | Jeremiah Adongo Ayinbila | `phase4/0294-codegen-arith` | Arithmetic, Unary & Logical Code Generation | `include/CodeGenArith.h`, `src/CodeGenArith.cpp` |
| **PS/CSC/23/0295(judahtawiah6-eng)** | Judah Fiifi Tawiah | `phase4/0295-codegen-mem` | Memory, Variables & Data Segment Code Generation | `include/CodeGenMemory.h`, `src/CodeGenMemory.cpp` |
| **PS/CSC/23/0297(bensonisaac001)** | Isaac Seyram Benson | `phase4/0297-codegen-branch` | Branches, Comparisons & Loop Jump Code Generation | `include/CodeGenBranch.h`, `src/CodeGenBranch.cpp` |
| **PS/CSC/23/0299(kwekuandoh2610-collab)** | Kweku Andoh | `phase4/0299-codegen-func` | Function Calls, ABI & Runtime I/O Code Generation | `include/CodeGenFunc.h`, `src/CodeGenFunc.cpp` |
| **PS/CSC/23/0301(Abdul-Mujeeb1852)** | Student 0301 | `phase4/0301-codegen-core` | Main CodeGenerator Coordinator | `include/CodeGenerator.h`, `src/CodeGenerator.cpp` |
| **PS/CSC/23/0303(CyberGhost500)** | Jonathan Armah Mensah | `phase4/0303-tests-docs` | Phase 4 Test Suite, Samples & Documentation | `tests/test_codegen.cpp`, `examples/sample4_codegen.min`, `README.md` |

---

## Building the Project

### Using Windows Batch Script (Recommended for Windows):
```cmd
build.bat
```
Binaries generated in `bin/`:
- `bin/compiler.exe` (main compiler executable)
- `bin/scanner.exe`, `bin/parser.exe`, `bin/ir.exe`, `bin/codegen.exe`
- `bin/test_scanner.exe`, `bin/test_parser.exe`, `bin/test_ir.exe`, `bin/test_codegen.exe`

### Using Makefile (Linux / macOS / MinGW):
```bash
make
./bin/compiler examples/sample4_codegen.min -o output.s
./bin/test_codegen
```

### Using CMake:
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

---

## Running the Compiler & Assembling Native Executables

### Generate x86-64 Assembly (Phase 4 Default):
```cmd
bin\compiler.exe examples\sample4_codegen.min -o output.s
```

### Assemble & Execute the Generated Assembly (with GCC / MinGW):
```cmd
gcc output.s -o program.exe
program.exe
```
Expected execution output for `sample4_codegen.min`:
```text
Factorial(5):
120
Sum(1..10):
55
Total ((120 + 55) * 2):
350
```

### Other Compiler Pipeline Modes:
```cmd
bin\compiler.exe examples\sample1.min --scan
bin\compiler.exe examples\sample2_parser.min --parse
bin\compiler.exe examples\sample3_ir.min --check
bin\compiler.exe examples\sample3_ir.min --ir
bin\compiler.exe examples\sample4_codegen.min --asm --win64
bin\compiler.exe examples\sample4_codegen.min --asm --sysv
```

### Run All Test Suites:
```cmd
bin\test_scanner.exe
bin\test_parser.exe
bin\test_ir.exe
bin\test_codegen.exe
```
