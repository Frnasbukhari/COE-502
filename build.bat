@echo off
REM builds bin\pagerank_serial.exe and bin\pagerank_omp.exe (-static so no MinGW DLLs are needed)
setlocal
where gcc >nul 2>nul || for /d %%D in ("%LOCALAPPDATA%\Microsoft\WinGet\Packages\BrechtSanders.WinLibs*") do set "PATH=%%D\mingw64\bin;%PATH%"
where gcc >nul 2>nul || (echo gcc not found, install it with: winget install BrechtSanders.WinLibs.POSIX.UCRT & exit /b 1)
if not exist bin mkdir bin
gcc -O2 -fopenmp -Wall -static -o bin\pagerank_serial.exe src\pagerank_serial.c -lm || exit /b 1
gcc -O2 -fopenmp -Wall -static -o bin\pagerank_omp.exe src\pagerank_omp.c -lm || exit /b 1
echo built bin\pagerank_serial.exe and bin\pagerank_omp.exe
