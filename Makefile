CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

SRCDIR = src
INCDIR = include
BUILDDIR = build
BINDIR = bin

SCANNER_SRCS = src/Token.cpp src/SourceBuffer.cpp src/ErrorHandler.cpp src/CommentFilter.cpp \
               src/IdentifierScanner.cpp src/LiteralScanner.cpp src/OperatorScanner.cpp src/Scanner.cpp
PARSER_SRCS  = src/AST.cpp src/ParseErrorHandler.cpp src/ParserCore.cpp src/PrimaryExprParser.cpp \
               src/BinaryExprParser.cpp src/ControlFlowParser.cpp src/DeclarationParser.cpp \
               src/Parser.cpp src/ASTPrinter.cpp
IR_SRCS      = src/SymbolTable.cpp src/SemanticErrorHandler.cpp src/TypeCheckerExpr.cpp \
               src/SemanticValidatorStmt.cpp src/IRInstruction.cpp src/IRGenExpr.cpp \
               src/IRGenControlFlow.cpp src/IRProgram.cpp
CODEGEN_SRCS = src/AsmEmitter.cpp src/RegisterAllocator.cpp src/StackFrame.cpp \
               src/CodeGenMemory.cpp src/CodeGenArith.cpp src/CodeGenBranch.cpp \
               src/CodeGenFunc.cpp src/CodeGenerator.cpp

SCANNER_OBJS = $(patsubst $(SRCDIR)/%.cpp, $(BUILDDIR)/%.o, $(SCANNER_SRCS))
PARSER_OBJS  = $(patsubst $(SRCDIR)/%.cpp, $(BUILDDIR)/%.o, $(PARSER_SRCS))
IR_OBJS      = $(patsubst $(SRCDIR)/%.cpp, $(BUILDDIR)/%.o, $(IR_SRCS))
CODEGEN_OBJS = $(patsubst $(SRCDIR)/%.cpp, $(BUILDDIR)/%.o, $(CODEGEN_SRCS))
ALL_OBJS     = $(SCANNER_OBJS) $(PARSER_OBJS) $(IR_OBJS) $(CODEGEN_OBJS)

all: compiler test_scanner test_parser test_ir test_codegen

compiler: $(BUILDDIR)/main.o $(ALL_OBJS)
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $(BINDIR)/$@ $^
	@cp $(BINDIR)/compiler $(BINDIR)/scanner 2>/dev/null || true
	@cp $(BINDIR)/compiler $(BINDIR)/parser 2>/dev/null || true
	@cp $(BINDIR)/compiler $(BINDIR)/ir 2>/dev/null || true
	@cp $(BINDIR)/compiler $(BINDIR)/codegen 2>/dev/null || true

test_scanner: $(BUILDDIR)/test_scanner.o $(SCANNER_OBJS)
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $(BINDIR)/$@ $^

test_parser: $(BUILDDIR)/test_parser.o $(SCANNER_OBJS) $(PARSER_OBJS)
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $(BINDIR)/$@ $^

test_ir: $(BUILDDIR)/test_ir.o $(SCANNER_OBJS) $(PARSER_OBJS) $(IR_OBJS)
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $(BINDIR)/$@ $^

test_codegen: $(BUILDDIR)/test_codegen.o $(ALL_OBJS)
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $(BINDIR)/$@ $^

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILDDIR)/test_scanner.o: tests/test_scanner.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILDDIR)/test_parser.o: tests/test_parser.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILDDIR)/test_ir.o: tests/test_ir.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILDDIR)/test_codegen.o: tests/test_codegen.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILDDIR) $(BINDIR) compiler parser scanner ir codegen test_scanner test_parser test_ir test_codegen *.exe *.s

.PHONY: all clean
