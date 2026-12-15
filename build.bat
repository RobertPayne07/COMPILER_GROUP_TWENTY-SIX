@echo off
echo ========================================================
echo Building Compiler Project (All 5 Phases: Complete)
echo ========================================================
if not exist bin mkdir bin

set SCANNER_SRCS=src/Token.cpp src/SourceBuffer.cpp src/ErrorHandler.cpp src/CommentFilter.cpp src/IdentifierScanner.cpp src/LiteralScanner.cpp src/OperatorScanner.cpp src/Scanner.cpp
set PARSER_SRCS=src/AST.cpp src/ParseErrorHandler.cpp src/ParserCore.cpp src/PrimaryExprParser.cpp src/BinaryExprParser.cpp src/ControlFlowParser.cpp src/DeclarationParser.cpp src/Parser.cpp src/ASTPrinter.cpp
set IR_SRCS=src/SymbolTable.cpp src/SemanticErrorHandler.cpp src/TypeCheckerExpr.cpp src/SemanticValidatorStmt.cpp src/IRInstruction.cpp src/IRGenExpr.cpp src/IRGenControlFlow.cpp src/IRProgram.cpp
set CODEGEN_SRCS=src/AsmEmitter.cpp src/RegisterAllocator.cpp src/StackFrame.cpp src/CodeGenMemory.cpp src/CodeGenArith.cpp src/CodeGenBranch.cpp src/CodeGenFunc.cpp src/CodeGenerator.cpp
set OPT_SRCS=src/ControlFlowGraph.cpp src/ConstantFolder.cpp src/AlgebraicOptimizer.cpp src/DeadCodeEliminator.cpp src/PeepholeOptimizer.cpp src/Optimizer.cpp

set ALL_SRCS=%SCANNER_SRCS% %PARSER_SRCS% %IR_SRCS% %CODEGEN_SRCS% %OPT_SRCS%

echo Compiling full 5-phase compiler binary (bin/compiler.exe)...
g++ -std=c++17 -Wall -Iinclude %ALL_SRCS% src/main.cpp -o bin/compiler.exe
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Compiler build failed!
    exit /b 1
)
copy bin\compiler.exe bin\scanner.exe >nul 2>&1
copy bin\compiler.exe bin\parser.exe >nul 2>&1
copy bin\compiler.exe bin\ir.exe >nul 2>&1
copy bin\compiler.exe bin\codegen.exe >nul 2>&1
copy bin\compiler.exe bin\optimizer.exe >nul 2>&1

echo Compiling Phase 1 Scanner unit tests (bin/test_scanner.exe)...
g++ -std=c++17 -Wall -Iinclude %SCANNER_SRCS% tests/test_scanner.cpp -o bin/test_scanner.exe
if %ERRORLEVEL% NEQ 0 exit /b 1

echo Compiling Phase 2 Parser unit tests (bin/test_parser.exe)...
g++ -std=c++17 -Wall -Iinclude %SCANNER_SRCS% %PARSER_SRCS% tests/test_parser.cpp -o bin/test_parser.exe
if %ERRORLEVEL% NEQ 0 exit /b 1

echo Compiling Phase 3 Semantics & IR unit tests (bin/test_ir.exe)...
g++ -std=c++17 -Wall -Iinclude %SCANNER_SRCS% %PARSER_SRCS% %IR_SRCS% tests/test_ir.cpp -o bin/test_ir.exe
if %ERRORLEVEL% NEQ 0 exit /b 1

echo Compiling Phase 4 Code Generation unit tests (bin/test_codegen.exe)...
g++ -std=c++17 -Wall -Iinclude %SCANNER_SRCS% %PARSER_SRCS% %IR_SRCS% %CODEGEN_SRCS% tests/test_codegen.cpp -o bin/test_codegen.exe
if %ERRORLEVEL% NEQ 0 exit /b 1

echo Compiling Phase 5 Optimizer unit tests (bin/test_optimizer.exe)...
g++ -std=c++17 -Wall -Iinclude %ALL_SRCS% tests/test_optimizer.cpp -o bin/test_optimizer.exe
if %ERRORLEVEL% NEQ 0 exit /b 1

echo [SUCCESS] All 5 phases and test suites built successfully into bin/
echo Demo:      scripts\run_demo.bat
echo Benchmark: bin\compiler.exe examples\benchmark_opt.min --benchmark
echo Optimize:  bin\compiler.exe examples\demo_final.min -O -o demo_opt.s
