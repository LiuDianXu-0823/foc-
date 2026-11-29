@echo off
setlocal
cd /d "%~dp0"

where git >nul 2>&1
if errorlevel 1 (
  echo [ERROR] git not found in PATH.
  pause
  exit /b 1
)

git rev-parse --git-dir >nul 2>&1
if errorlevel 1 (
  echo [ERROR] This folder is not a git repository.
  pause
  exit /b 1
)

echo === git add -A ===
git add -A

git diff --cached --quiet
if not errorlevel 1 goto push

echo.
echo === staged changes ===
git --no-pager diff --cached --stat
echo.

set "MSG=%~1"
if not "%MSG%"=="" goto haveMsg
for /f "tokens=1 delims= " %%a in ("%DATE%") do set "D=%%a"
if "%D%"=="" set "D=%DATE:~0,10%"
set "T=%TIME:~0,5%"
set "T=%T: =0%"
set "MSG=chore: update %D% %T%"
:haveMsg

git commit -m "%MSG%"
if errorlevel 1 (
  echo [ERROR] commit failed
  pause
  exit /b 1
)

:push
echo.
echo === git push ===
git push
if errorlevel 1 (
  echo.
  echo [WARN] push failed. If remote has newer commits, run: git pull --rebase
  pause
  exit /b 1
)

echo.
echo [OK] Done.
ping -n 4 127.0.0.1 >nul
exit /b 0
