@echo off
setlocal DisableDelayedExpansion
pushd "%~dp0" || exit /b 1
setlocal EnableDelayedExpansion

:menu
echo(
title Tool18
echo Tool18 - Balong file tools
echo(
echo 1. View a partition table file
echo 2. View the partition table inside a USB loader
echo 3. Extract a partition table to ptable.bin
echo 4. Replace the partition table inside a USB loader
echo 5. Check whether a USB loader can be patched
echo 6. Save a patched USB loader to a new file
echo Q. Quit
choice /c 123456Q /n /m "Select an option: "
if errorlevel 7 goto quit
if errorlevel 6 goto patch
if errorlevel 5 goto check
if errorlevel 4 goto replace
if errorlevel 3 goto extract
if errorlevel 2 goto viewloader
if errorlevel 1 goto viewtable
goto quit

:viewtable
call :readinput "Partition table file"
if errorlevel 1 goto back
ptable-list.exe "!input!"
goto back

:viewloader
call :readinput "USB loader file"
if errorlevel 1 goto back
ptable-injector.exe -m "!input!"
goto back

:extract
if exist ptable.bin (
    echo ptable.bin already exists in this folder. Move it before extracting again.
    goto back
)
call :readinput "USB loader file"
if errorlevel 1 goto back
ptable-injector.exe -x "!input!"
if exist ptable.bin echo Saved ptable.bin in the toolkit folder.
goto back

:replace
call :readinput "USB loader file"
if errorlevel 1 goto back
set "loader=!input!"
call :readinput "Replacement partition table file"
if errorlevel 1 goto back
choice /c NY /n /m "Modify the selected loader file in place? [N/Y] "
if errorlevel 3 goto back
if not errorlevel 2 goto back
ptable-injector.exe -r "!input!" "!loader!"
goto back

:check
call :readinput "USB loader file"
if errorlevel 1 goto back
loader-patch.exe "!input!"
goto back

:patch
call :readinput "USB loader file"
if errorlevel 1 goto back
set "output="
set /p "output=New output file path: "
if not defined output goto back
set "output=!output:"=!"
if not defined output goto back
if exist "!output!" (
    echo The output path already exists. Choose a new file.
    goto back
)
loader-patch.exe -o "!output!" "!input!"
if exist "!output!" echo Output file created. Check the signature result above.
goto back

:readinput
set "input="
set /p "input=%~1: "
if not defined input exit /b 1
set "input=!input:"=!"
if not defined input exit /b 1
if not exist "!input!" (
    echo File does not exist.
    exit /b 1
)
exit /b 0

:back
echo(
pause
goto menu

:quit
popd
exit /b 0
