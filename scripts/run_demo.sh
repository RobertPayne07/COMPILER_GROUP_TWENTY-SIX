#!/usr/bin/env bash
# PS/CSC/23/0301: Phase 5 End-to-End Compilation, Optimization Benchmark & Final Demo Script (Linux/macOS)
set -e

echo "========================================================"
echo "   COMPILER_GROUP_ONE - PHASE 5 FINAL DEMO & BENCHMARK"
echo "========================================================"

echo "[1/5] Building full 5-phase compiler and test suites..."
make

echo ""
echo "[2/5] Running all 5 Phase Test Suites..."
./bin/test_scanner
./bin/test_parser
./bin/test_ir
./bin/test_codegen
./bin/test_optimizer

echo ""
echo "[3/5] Running Optimization Benchmark on examples/benchmark_opt.min..."
./bin/compiler examples/benchmark_opt.min --benchmark

echo ""
echo "[4/5] Compiling Final Demo Program (examples/demo_final.min)..."
./bin/compiler examples/demo_final.min --asm -o demo_unopt.s
./bin/compiler examples/demo_final.min -O -o demo_opt.s

echo ""
echo "[5/5] Assembling and Running Native Executables with GCC..."
gcc -no-pie demo_unopt.s -o demo_unopt
gcc -no-pie demo_opt.s -o demo_opt

echo ""
echo "--- Output of Unoptimized Binary (./demo_unopt) ---"
./demo_unopt

echo ""
echo "--- Output of Optimized Binary (./demo_opt) ---"
./demo_opt

echo ""
echo "========================================================"
echo "   FINAL DEMO COMPLETED SUCCESSFULLY!"
echo "========================================================"
