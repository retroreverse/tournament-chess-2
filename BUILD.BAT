@echo off
rem Top-level native DOS/Windows build script for tournament-chess2
rem Usage:
rem   BUILD.BAT        - build all available targets
rem   BUILD.BAT DOS    - build DOS target only
rem   BUILD.BAT NT     - build Windows NT target only
rem   BUILD.BAT UTILS  - build support utilities only

set TARGET=%1
if "%TARGET%"=="" set TARGET=ALL

if /i "%TARGET%"=="ALL" goto do_dos
if /i "%TARGET%"=="DOS" goto do_dos
goto check_nt
:do_dos
pushd dos
call BUILD.BAT
if errorlevel 1 (popd & exit /b 1)
popd
if /i "%TARGET%"=="DOS" goto end
:check_nt
if /i "%TARGET%"=="ALL" goto do_nt
if /i "%TARGET%"=="NT" goto do_nt
goto check_utils
:do_nt
pushd nt
call BUILD.BAT
if errorlevel 1 (popd & exit /b 1)
popd
if /i "%TARGET%"=="NT" goto end
:check_utils
if /i "%TARGET%"=="ALL" goto do_utils
if /i "%TARGET%"=="UTILS" goto do_utils
goto end
:do_utils
if exist utils\ttichspl\BUILD.BAT (pushd utils\ttichspl & call BUILD.BAT & popd)

:end
echo Done.
