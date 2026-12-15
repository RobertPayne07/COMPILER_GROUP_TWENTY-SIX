# Compiler Construction Project — Complete 5-Phase Compiler

**Group Name:** COMPILER_GROUP_ONE  
**Implementation Language:** C++17  
**Build Systems:** Windows Batch (`build.bat`), `Makefile`, `CMakeLists.txt`  
**Final Submission (Phase 5):** December 13, 2026 (Week 8)  

---

## Overview & 5-Phase Pipeline

This repository contains the complete 5-phase compiler implementation for the class mini-language, built incrementally across all five milestones:

| Phase | Deliverable | Due Date | Status | Summary |
| :---: | :--- | :--- | :---: | :--- |
| **1** | **Scanner (Lexer)** | Oct 25, 2026 (Week 3) | Completed | Modular lexical analyzer with line/column coordinate tracking, whitespace & comment stripping (`//`, `/* */`), keywords, literals, multi-character operator lookahead, and lexical error diagnostics. |
| **2** | **Parser** | Nov 8, 2026 (Week 5) | Completed | Recursive-descent syntax analyzer with operator precedence climbing, panic-mode syntax error recovery, Abstract Syntax Tree (AST) construction, and tree visualization (`ASTPrinter`). |
| **3** | **Semantic Analysis & IR** | Nov 22, 2026 (Week 6) | Completed | Nested scoped Symbol Table, static type checking & widening rules, control-flow validation (`break`/`continue`/return types), and Three-Address Code (TAC) Intermediate Representation (IR) generation. |
| **4** | **Code Generation** | Dec 6, 2026 (Week 7) | Completed | Native x86-64 assembly generator (`.s`) with scratch register allocation, 16-byte aligned stack frames, Win64 & SysV64 ABI calling conventions, and C runtime I/O (`printf`/`scanf`). |
| **5** | **Optimizer + Final Demo** | Dec 13, 2026 (Week 8) | Completed | Basic Block Control Flow Graph (CFG), Constant Folding & Propagation, Algebraic Identities & Strength Reduction, Dead & Unreachable Code Elimination, Peephole Assembly Optimization, and end-to-end compilation benchmarks & demo scripts. |

---

## Repository Structure

```text
COMPILER_GROUP_ONE/
├── include/                  # C++17 headers for all 5 compiler phases
├── src/                      # C++17 source implementations + CLI driver (main.cpp)
├── tests/                    # Automated unit & regression test suites for Phases 1–5
│   ├── test_scanner.cpp
│   ├── test_parser.cpp
│   ├── test_ir.cpp
│   ├── test_codegen.cpp
│   └── test_optimizer.cpp
├── examples/                 # Mini-language sample, error, benchmark & final demo programs
│   ├── sample1.min
│   ├── sample_errors.min
│   ├── sample2_parser.min
│   ├── sample3_ir.min
│   ├── sample3_semantic_errors.min
│   ├── sample4_codegen.min
│   ├── benchmark_opt.min
│   └── demo_final.min
├── scripts/                  # Automated end-to-end demo & benchmark runners
│   ├── run_demo.bat
│   └── run_demo.sh
├── docs/                     # Final demo & terminal transcript checklist
│   └── FINAL_DEMO_CHECKLIST.md
├── build.bat                 # Windows build script
├── Makefile                  # Linux / macOS / MinGW Makefile
├── CMakeLists.txt            # Cross-platform CMake build configuration
└── README.md                 # Project documentation
```

---

## Team Contributions & Commit Ownership (All 5 Phases)

### Phase 1: Scanner (Lexer)

| Index Number(Github Username) | Member Name | Branch | Assigned Component | Key Files |
| :--- | :--- | :--- | :--- | :--- |
| **PS/CSC/23/0302 (RobertPayne07)** | Payne Vincent Robert *(Repo Admin)* | `phase1/0302-cli-build` | CLI Driver & Build System | `src/main.cpp`, `CMakeLists.txt`, `Makefile`, `build.bat` |
| **PS/CSC/23/0291 (trapforever)** | Ernest Amoako Agyemang | `phase1/0291-token-model` | Token Types & Serialization | `include/Token.h`, `src/Token.cpp` |
| **PS/CSC/23/0292 (yassinalhassan-pixel)** | Yassin Alhassan | `phase1/0292-source-buffer` | File I/O & Coordinate Tracker | `include/SourceBuffer.h`, `src/SourceBuffer.cpp` |
| **PS/CSC/23/0293 (Cypher563k)** | Mohammed Abdul Hamid | `phase1/0293-comment-filter` | Whitespace & Comment Stripper | `include/CommentFilter.h`, `src/CommentFilter.cpp` |
| **PS/CSC/23/0294 (Jerryadongo)** | Jeremiah Adongo Ayinbila | `phase1/0294-identifiers` | Keywords & Identifiers Scanner | `include/IdentifierScanner.h`, `src/IdentifierScanner.cpp` |
| **PS/CSC/23/0295 (judahtawiah6-eng)** | Judah Fiifi Tawiah | `phase1/0295-literals` | Numeric & String/Char Literals | `include/LiteralScanner.h`, `src/LiteralScanner.cpp` |
| **PS/CSC/23/0297 (bensonisaac001)** | Isaac Seyram Benson | `phase1/0297-operators` | Operators & Delimiters | `include/OperatorScanner.h`, `src/OperatorScanner.cpp` |
| **PS/CSC/23/0299 (kwekuandoh2610-collab)** | Kweku Andoh | `phase1/0299-error-handler` | Lexical Error Diagnostics | `include/ErrorHandler.h`, `src/ErrorHandler.cpp` |
| **PS/CSC/23/0301 (Abdul-Mujeeb1852)** | Student 0301 | `phase1/0301-scanner-core` | Scanner Coordinator Pipeline | `include/Scanner.h`, `src/Scanner.cpp` |
| **PS/CSC/23/0303 (CyberGhost500)** | Jonathan Armah Mensah | `phase1/0303-tests-docs` | Test Suite & Documentation | `tests/test_scanner.cpp`, `examples/sample1.min`, `examples/sample_errors.min`, `README.md` |

---

### Phase 2: Parser

| Index Number | Member Name | Branch | Assigned Component | Key Files |
| :--- | :--- | :--- | :--- | :--- |
| **PS/CSC/23/0302** | Payne Vincent Robert *(Repo Admin)* | `phase2/0302-cli-build` | CLI Integration & Build System | `src/main.cpp`, `CMakeLists.txt`, `Makefile`, `build.bat` |
| **PS/CSC/23/0291** | Ernest Amoako Agyemang | `phase2/0291-ast-model` | AST Base & Node Hierarchy | `include/AST.h`, `src/AST.cpp` |
| **PS/CSC/23/0292** | Yassin Alhassan | `phase2/0292-parser-core` | Parser Core & Token Stream | `include/ParserCore.h`, `src/ParserCore.cpp` |
| **PS/CSC/23/0293** | Mohammed Abdul Hamid | `phase2/0293-syntax-errors` | Syntax Diagnostics & Error Recovery | `include/ParseErrorHandler.h`, `src/ParseErrorHandler.cpp` |
| **PS/CSC/23/0294** | Jeremiah Adongo Ayinbila | `phase2/0294-primary-expr` | Primary & Unary Expression Parsing | `include/PrimaryExprParser.h`, `src/PrimaryExprParser.cpp` |
| **PS/CSC/23/0295** | Judah Fiifi Tawiah | `phase2/0295-binary-expr` | Binary Expressions & Operator Precedence | `include/BinaryExprParser.h`, `src/BinaryExprParser.cpp` |
| **PS/CSC/23/0297** | Isaac Seyram Benson | `phase2/0297-control-flow` | Control Flow Statements (`if`, `while`, `for`) | `include/ControlFlowParser.h`, `src/ControlFlowParser.cpp` |
| **PS/CSC/23/0299** | Kweku Andoh | `phase2/0299-declarations` | Variable & Function Declarations | `include/DeclarationParser.h`, `src/DeclarationParser.cpp` |
| **PS/CSC/23/0301** | Student 0301 | `phase2/0301-parser-orchestrator` | Parser Coordinator & Program Parser | `include/Parser.h`, `src/Parser.cpp` |
| **PS/CSC/23/0303** | Jonathan Armah Mensah | `phase2/0303-ast-tests-docs` | AST Visualizer, Tests & Docs | `include/ASTPrinter.h`, `src/ASTPrinter.cpp`, `tests/test_parser.cpp`, `examples/sample2_parser.min`, `README.md` |

---

### Phase 3: Semantic Analysis & Intermediate Representation (IR)

| Index Number | Member Name | Branch | Assigned Component | Key Files |
| :--- | :--- | :--- | :--- | :--- |
| **PS/CSC/23/0302** | Payne Vincent Robert *(Repo Admin)* | `phase3/0302-cli-build` | CLI Integration & Multi-Target Build | `src/main.cpp`, `CMakeLists.txt`, `Makefile`, `build.bat` |
| **PS/CSC/23/0291** | Ernest Amoako Agyemang | `phase3/0291-symbol-table` | Symbol Table & Scoping Architecture | `include/SymbolTable.h`, `src/SymbolTable.cpp` |
| **PS/CSC/23/0292** | Yassin Alhassan | `phase3/0292-semantic-errors` | Semantic Diagnostics & Type Rules | `include/SemanticErrorHandler.h`, `src/SemanticErrorHandler.cpp` |
| **PS/CSC/23/0293** | Mohammed Abdul Hamid | `phase3/0293-type-checker` | Expression Type Checking & Validation | `include/TypeCheckerExpr.h`, `src/TypeCheckerExpr.cpp` |
| **PS/CSC/23/0294** | Jeremiah Adongo Ayinbila | `phase3/0294-stmt-validator` | Statement & Control Flow Semantic Validation | `include/SemanticValidatorStmt.h`, `src/SemanticValidatorStmt.cpp` |
| **PS/CSC/23/0295** | Judah Fiifi Tawiah | `phase3/0295-ir-model` | Three-Address Code Architecture & Temps | `include/IRInstruction.h`, `src/IRInstruction.cpp` |
| **PS/CSC/23/0297** | Isaac Seyram Benson | `phase3/0297-ir-expr` | Expression & Assignment IR Lowering | `include/IRGenExpr.h`, `src/IRGenExpr.cpp` |
| **PS/CSC/23/0299** | Kweku Andoh | `phase3/0299-ir-control-flow` | Control Flow, Loops & Jump IR Lowering | `include/IRGenControlFlow.h`, `src/IRGenControlFlow.cpp` |
| **PS/CSC/23/0301** | Student 0301 | `phase3/0301-ir-coordinator` | IR Program Coordinator & Analyzer Pipeline | `include/IRProgram.h`, `src/IRProgram.cpp` |
| **PS/CSC/23/0303** | Jonathan Armah Mensah | `phase3/0303-tests-docs` | Phase 3 Test Suite, Samples & Docs | `tests/test_ir.cpp`, `examples/sample3_ir.min`, `examples/sample3_semantic_errors.min`, `README.md` |

---

### Phase 4: Code Generation (x86-64 Assembly)

| Index Number | Member Name | Branch | Assigned Component | Key Files |
| :--- | :--- | :--- | :--- | :--- |
| **PS/CSC/23/0302** | Payne Vincent Robert *(Repo Admin)* | `phase4/0302-cli-build` | CLI Integration (`--asm`, `-o`, ABI flags) & Build Scripts | `src/main.cpp`, `CMakeLists.txt`, `Makefile`, `build.bat` |
| **PS/CSC/23/0291** | Ernest Amoako Agyemang | `phase4/0291-asm-emitter` | Target Assembly Emitter & Section Builder | `include/AsmEmitter.h`, `src/AsmEmitter.cpp` |
| **PS/CSC/23/0292** | Yassin Alhassan | `phase4/0292-reg-allocator` | Register Allocator & Descriptor Table | `include/RegisterAllocator.h`, `src/RegisterAllocator.cpp` |
| **PS/CSC/23/0293** | Mohammed Abdul Hamid | `phase4/0293-stack-frame` | Stack Frame & Activation Record Manager | `include/StackFrame.h`, `src/StackFrame.cpp` |
| **PS/CSC/23/0294** | Jeremiah Adongo Ayinbila | `phase4/0294-codegen-arith` | Arithmetic, Unary & Logical Code Generation | `include/CodeGenArith.h`, `src/CodeGenArith.cpp` |
| **PS/CSC/23/0295** | Judah Fiifi Tawiah | `phase4/0295-codegen-mem` | Memory, Variables & Data Segment Code Generation | `include/CodeGenMemory.h`, `src/CodeGenMemory.cpp` |
| **PS/CSC/23/0297** | Isaac Seyram Benson | `phase4/0297-codegen-branch` | Branches, Comparisons & Loop Jump Code Generation | `include/CodeGenBranch.h`, `src/CodeGenBranch.cpp` |
| **PS/CSC/23/0299** | Kweku Andoh | `phase4/0299-codegen-func` | Function Calls, ABI & Runtime I/O Code Generation | `include/CodeGenFunc.h`, `src/CodeGenFunc.cpp` |
| **PS/CSC/23/0301** | Student 0301 | `phase4/0301-codegen-core` | Main CodeGenerator Coordinator | `include/CodeGenerator.h`, `src/CodeGenerator.cpp` |
| **PS/CSC/23/0303** | Jonathan Armah Mensah | `phase4/0303-tests-docs` | Phase 4 Test Suite, Samples & Documentation | `tests/test_codegen.cpp`, `examples/sample4_codegen.min`, `README.md` |

---

### Phase 5: Optimizer + Final Demo

| Index Number | Member Name | Branch | Assigned Component | Key Files |
| :--- | :--- | :--- | :--- | :--- |
| **PS/CSC/23/0291** | Ernest Amoako Agyemang | `phase5/0291-cfg-builder` | Basic Block Partitioner & Control Flow Graph | `include/ControlFlowGraph.h`, `src/ControlFlowGraph.cpp` |
| **PS/CSC/23/0292** | Yassin Alhassan | `phase5/0292-const-folding` | Constant Folding & Constant Propagation | `include/ConstantFolder.h`, `src/ConstantFolder.cpp` |
| **PS/CSC/23/0293** | Mohammed Abdul Hamid | `phase5/0293-algebraic-opt` | Algebraic Identities & Strength Reduction | `include/AlgebraicOptimizer.h`, `src/AlgebraicOptimizer.cpp` |
| **PS/CSC/23/0294** | Jeremiah Adongo Ayinbila | `phase5/0294-dead-code-elim` | Dead Code & Unreachable Code Elimination | `include/DeadCodeEliminator.h`, `src/DeadCodeEliminator.cpp` |
| **PS/CSC/23/0295** | Judah Fiifi Tawiah | `phase5/0295-peephole-opt` | Peephole x86-64 Assembly Optimizer | `include/PeepholeOptimizer.h`, `src/PeepholeOptimizer.cpp` |
| **PS/CSC/23/0297** | Isaac Seyram Benson | `phase5/0297-optimizer-core` | Optimizer Pass Pipeline & Metrics Tracker | `include/Optimizer.h`, `src/Optimizer.cpp` |
| **PS/CSC/23/0299** | Kweku Andoh | `phase5/0299-demo-programs` | Final Demo & Benchmark Mini-Language Programs | `examples/demo_final.min`, `examples/benchmark_opt.min` |
| **PS/CSC/23/0301** | Student 0301 | `phase5/0301-benchmark-suite` | End-to-End Demo Runner & Transcript Checklist | `scripts/run_demo.bat`, `scripts/run_demo.sh`, `docs/FINAL_DEMO_CHECKLIST.md` |
| **PS/CSC/23/0302** | Payne Vincent Robert *(Repo Admin)* | `phase5/0302-cli-build` | Final CLI Integration (`-O`, `--benchmark`, `--cfg`) & Build | `src/main.cpp`, `CMakeLists.txt`, `Makefile`, `build.bat` |
| **PS/CSC/23/0303** | Jonathan Armah Mensah | `phase5/0303-tests-docs` | Phase 5 Optimizer Test Suite & Final Documentation | `tests/test_optimizer.cpp`, `README.md` |

---

## Building the Project

### Option 1: Windows Batch Script (Recommended for Windows)
```cmd
build.bat
```
Binaries generated in `bin/`:
- `bin/compiler.exe` (main unified 5-phase compiler)
- `bin/scanner.exe`, `bin/parser.exe`, `bin/ir.exe`, `bin/codegen.exe`, `bin/optimizer.exe`
- `bin/test_scanner.exe` (Phase 1 unit tests)
- `bin/test_parser.exe` (Phase 2 unit tests)
- `bin/test_ir.exe` (Phase 3 unit tests)
- `bin/test_codegen.exe` (Phase 4 unit tests)
- `bin/test_optimizer.exe` (Phase 5 unit tests)

### Option 2: Makefile (Linux / macOS / MinGW)
```bash
make
./bin/compiler examples/demo_final.min -O -o demo_opt.s
./bin/test_optimizer
```

### Option 3: CMake
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

---

## Running the Compiler & All Pipeline Modes

### Full CLI Options Reference
```text
--scan        Run Phase 1 Scanner (token stream)
--parse       Run Phase 2 Parser (Abstract Syntax Tree)
--check       Run Phase 3 Semantic Analysis (scope & type checks)
--ir          Run Phase 3 IR Generator (Three-Address Code; combine with -O for optimized IR)
--cfg         Display Phase 5 Control Flow Graph basic blocks
--asm, -S     Run Phase 4 x86-64 Code Generator [default]
-O, --opt     Enable Phase 5 IR + Peephole Assembly Optimizations
--benchmark   Compare unoptimized vs optimized IR & x86-64 assembly metrics
-o <file>     Write generated assembly to <file>
--win64       Target Windows x64 ABI [default on Windows]
--sysv        Target Linux/macOS SysV x86-64 ABI
--help, -h    Display help message
```

### Example Commands by Phase
```cmd
:: Phase 1 — Lexical Analysis (Scanner)
bin\compiler.exe examples\sample1.min --scan

:: Phase 2 — Syntax Analysis (Parser / AST)
bin\compiler.exe examples\sample2_parser.min --parse

:: Phase 3 — Semantic Analysis & Three-Address Code (IR)
bin\compiler.exe examples\sample3_ir.min --check
bin\compiler.exe examples\sample3_ir.min --ir

:: Phase 4 — Unoptimized x86-64 Code Generation & Native Execution
bin\compiler.exe examples\sample4_codegen.min --asm -o output.s
gcc output.s -o program.exe
program.exe

:: Phase 5 — CFG, Optimization Benchmarks & Optimized Native Execution
bin\compiler.exe examples\benchmark_opt.min --cfg
bin\compiler.exe examples\benchmark_opt.min --benchmark
bin\compiler.exe examples\demo_final.min -O -o demo_opt.s
gcc demo_opt.s -o demo_opt.exe
demo_opt.exe
```

### Running All 5 Test Suites
```cmd
bin\test_scanner.exe
bin\test_parser.exe
bin\test_ir.exe
bin\test_codegen.exe
bin\test_optimizer.exe
```

### One-Command Final Demo & Evidence Capture
- **Windows:** `scripts\run_demo.bat`
- **Linux / macOS:** `./scripts/run_demo.sh`
- **PowerShell Transcript Capture:**
  ```powershell
  Start-Transcript -Path "docs\demo_transcript.txt"
  .\scripts\run_demo.bat
  Stop-Transcript
  ```

---

## Sample Outputs Across All 5 Phases

### Phase 1 Sample Output — Scanner Token Table (`sample1.min`)
```text
========================================================
                  SCANNER OUTPUT REPORT                 
========================================================
Line  Col   Token Type          Lexeme
--------------------------------------------------------
5     1     KEYWORD_INT         int
5     5     IDENTIFIER          factorial
5     14    DELIM_LPAREN        (
5     15    KEYWORD_INT         int
5     19    IDENTIFIER          n
5     20    DELIM_RPAREN        )
5     22    DELIM_LBRACE        {
...
========================================================
Total Tokens: 84
Scanning completed successfully with 0 errors.
```

### Phase 2 Sample Output — Abstract Syntax Tree (`sample2_parser.min`)
```text
========================================================
               PARSER OUTPUT: ABSTRACT SYNTAX TREE      
========================================================
Program [line 4, col 1]
  VarDecl: globalCount : int [line 4, col 1]
    Initializer:
      Literal (0) [line 4, col 19]
  FunctionDecl: calculate -> int [line 6, col 1]
    Parameters:
      base : int
      multiplier : int
    BlockStmt [line 6, col 41]
      VarDecl: total : int [line 7, col 5]
        Initializer:
          Literal (0) [line 7, col 17]
      ForStmt [line 10, col 5]
        Init:
          ExprStmt [line 10, col 10]
            AssignExpr: i = [line 10, col 12]
              Literal (0) [line 10, col 14]
        Condition:
          BinaryExpr (<) [line 10, col 19]
            Variable (i) [line 10, col 17]
            Variable (multiplier) [line 10, col 21]
...
========================================================
Parsing completed successfully with 0 syntax errors!
========================================================
```

### Phase 3 Sample Output — Three-Address Code (`sample3_ir.min`)
```text
========================================================
       PHASE 3: THREE-ADDRESS CODE (TAC) GENERATION     
========================================================

--- Generated Three-Address Code ---

  globalMultiplier = 2
func power:
  result = 1
  i = 0
L0:
  t0 = i < exp
  ifFalse t0 goto L2
  t1 = result * base
  result = t1
L1:
  t2 = i + 1
  i = t2
  goto L0
L2:
  return result
end_func power

func compute:
  ans = 0
  t3 = x > y
  ifFalse t3 goto L3
  param x
  param 2
  t4 = call power, 2
  t5 = t4 + y
  ans = t5
  goto L4
L3:
  param y
  param 2
  t6 = call power, 2
  t7 = t6 - x
  ans = t7
L4:
  t8 = ans * globalMultiplier
  ans = t8
  return ans
end_func compute
...
========================================================
Total IR Instructions: 47
IR Generation completed successfully with 0 errors!
========================================================
```

### Phase 4 Sample Output — Native x86-64 Execution (`sample4_codegen.min`)
```text
Factorial(5):
120
Sum(1..10):
55
Total ((120 + 55) * 2):
350
```

### Phase 5 Sample Output — Final Optimized Demo (`demo_final.min`)
```text
=== COMPILER_GROUP_ONE Final Demo ===
Fibonacci(10):
55
Factorial(6):
720
Combined Result:
1495
```
