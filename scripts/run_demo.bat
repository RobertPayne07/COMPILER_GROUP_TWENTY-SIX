@echo off
REM PS/CSC/23/0301: Phase 5 End-to-End Compilation, Optimization Benchmark & Final Demo Script (Windows)

echo ========================================================
echo    COMPILER_GROUP_ONE - PHASE 5 FINAL DEMO & BENCHMARK
echo ========================================================

echo [1/5] Building full 5-phase compiler and test suites...
call build.bat
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Build failed!
    exit /b 1
)

echo.
echo [2/5] Running all 5 Phase Test Suites...
bin\test_scanner.exe
if %ERRORLEVEL% NEQ 0 exit /b 1
bin\test_parser.exe
if %ERRORLEVEL% NEQ 0 exit /b 1
bin\test_ir.exe
if %ERRORLEVEL% NEQ 0 exit /b 1
bin\test_codegen.exe
if %ERRORLEVEL% NEQ 0 exit /b 1
bin\test_optimizer.exe
if %ERRORLEVEL% NEQ 0 exit /b 1

echo.
echo [3/5] Running Optimization Benchmark on benchmark_opt.min...
bin\compiler.exe examples\benchmark_opt.min --benchmark

echo.
echo [4/5] Compiling Final Demo Program (examples\demo_final.min)...
echo --- Unoptimized Build ---
bin\compiler.exe examples\demo_final.min --asm -o demo_unopt.s
echo --- Optimized Build (-O) ---
bin\compiler.exe examples\demo_final.min -O -o demo_opt.s

echo.
echo [5/5] Assembling and Running Native Executables with GCC...
gcc demo_unopt.s -o demo_unopt.exe
if %ERRORLEVEL% NEQ 0 (
    echo [WARN] GCC not found in PATH; skipping native assembly execution.
    exit /b 0
)
gcc demo_opt.s -o demo_opt.exe

echo.
echo --- Output of Unoptimized Binary (demo_unopt.exe) ---
demo_unopt.exe

echo.
echo --- Output of Optimized Binary (demo_opt.exe) ---
demo_opt.exe

echo.
echo ========================================================
echo    FINAL DEMO COMPLETED SUCCESSFULLY!
echo ========================================================
