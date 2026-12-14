cmake_minimum_required(VERSION 3.15)
project(CompilerGroupOne VERSION 5.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# Phase 1 Sources
set(SCANNER_SOURCES
    src/Token.cpp
    src/SourceBuffer.cpp
    src/ErrorHandler.cpp
    src/CommentFilter.cpp
    src/IdentifierScanner.cpp
    src/LiteralScanner.cpp
    src/OperatorScanner.cpp
    src/Scanner.cpp
)

# Phase 2 Sources
set(PARSER_SOURCES
    src/AST.cpp
    src/ParseErrorHandler.cpp
    src/ParserCore.cpp
    src/PrimaryExprParser.cpp
    src/BinaryExprParser.cpp
    src/ControlFlowParser.cpp
    src/DeclarationParser.cpp
    src/Parser.cpp
    src/ASTPrinter.cpp
)

# Phase 3 Sources
set(SEMANTIC_IR_SOURCES
    src/SymbolTable.cpp
    src/SemanticErrorHandler.cpp
    src/TypeCheckerExpr.cpp
    src/SemanticValidatorStmt.cpp
    src/IRInstruction.cpp
    src/IRGenExpr.cpp
    src/IRGenControlFlow.cpp
    src/IRProgram.cpp
)

# Phase 4 Sources
set(CODEGEN_SOURCES
    src/AsmEmitter.cpp
    src/RegisterAllocator.cpp
    src/StackFrame.cpp
    src/CodeGenMemory.cpp
    src/CodeGenArith.cpp
    src/CodeGenBranch.cpp
    src/CodeGenFunc.cpp
    src/CodeGenerator.cpp
)

# Phase 5 Sources
set(OPTIMIZER_SOURCES
    src/ControlFlowGraph.cpp
    src/ConstantFolder.cpp
    src/AlgebraicOptimizer.cpp
    src/DeadCodeEliminator.cpp
    src/PeepholeOptimizer.cpp
    src/Optimizer.cpp
)

set(ALL_SOURCES ${SCANNER_SOURCES} ${PARSER_SOURCES} ${SEMANTIC_IR_SOURCES} ${CODEGEN_SOURCES} ${OPTIMIZER_SOURCES})

# Executables
add_executable(compiler src/main.cpp ${ALL_SOURCES})
add_executable(scanner src/main.cpp ${ALL_SOURCES})
add_executable(parser src/main.cpp ${ALL_SOURCES})
add_executable(ir src/main.cpp ${ALL_SOURCES})
add_executable(codegen src/main.cpp ${ALL_SOURCES})
add_executable(optimizer src/main.cpp ${ALL_SOURCES})

# Test Suites
add_executable(test_scanner tests/test_scanner.cpp ${SCANNER_SOURCES})
add_executable(test_parser tests/test_parser.cpp ${SCANNER_SOURCES} ${PARSER_SOURCES})
add_executable(test_ir tests/test_ir.cpp ${SCANNER_SOURCES} ${PARSER_SOURCES} ${SEMANTIC_IR_SOURCES})
add_executable(test_codegen tests/test_codegen.cpp ${SCANNER_SOURCES} ${PARSER_SOURCES} ${SEMANTIC_IR_SOURCES} ${CODEGEN_SOURCES})
add_executable(test_optimizer tests/test_optimizer.cpp ${ALL_SOURCES})
