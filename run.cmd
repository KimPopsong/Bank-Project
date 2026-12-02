@echo off
setlocal

where g++ >nul 2>&1
if errorlevel 1 (
    echo A MinGW-w64 g++ with C++17 and thread support must be on PATH. 1>&2
    exit /b 1
)

pushd "%~dp0" || exit /b 1
set "build_dir=%TEMP%\bank-project-%RANDOM%-%RANDOM%"
mkdir "%build_dir%" || (
    popd
    exit /b 1
)

g++ -std=c++17 -Wall -Wextra -Wpedantic -pthread main.cpp Bank.cpp BankAccount.cpp BankWithoutMutex.cpp BankAccountWithoutMutex.cpp -o "%build_dir%\test_project.exe"
set "result=%errorlevel%"
if not "%result%"=="0" goto cleanup

"%build_dir%\test_project.exe"
set "result=%errorlevel%"

:cleanup
if exist "%build_dir%\test_project.exe" del /q "%build_dir%\test_project.exe"
rmdir "%build_dir%"
popd
exit /b %result%
