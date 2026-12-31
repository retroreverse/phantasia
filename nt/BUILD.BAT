@echo off
rem Native Windows Borland C++ 5.0 (BCC32 + TLINK32) build for EWEPNT.DLL (Worldgroup 3.x NT)
if "%BC5%"=="" set BC5=C:\BC5
if "%WGDEV%"=="" set WGDEV=C:\WGDEV
if not exist obj mkdir obj
if not exist out mkdir out
set CFLAGS=-c -3 -Od -k- -a4 -WM -D_RTLDLL -K -w- -DGCWINNT -DBTVFILE=DFAFILE -DMSGFILE=HMCVFILE -Dfar= -D_far= -D__far= -Dnear= -Dhuge= -D_loadds=
for %%F in (D09.C E2.C E3.C E4.C E5.C E6A.C E6B.C E6C.C E6D.C wg3_compat.c) do (
    %BC5%\BIN\BCC32 %CFLAGS% -I. -I%WGDEV%\INC -I%BC5%\INCLUDE -nobj %%F
    if errorlevel 1 exit /b 1
)
%BC5%\BIN\TLINK32 -V3.10 -Tpd -ap -m -s -L%BC5%\LIB %BC5%\LIB\C0D32.OBJ+obj\D09.OBJ+obj\E2.OBJ+obj\E3.OBJ+obj\E4.OBJ+obj\E5.OBJ+obj\E6A.OBJ+obj\E6B.OBJ+obj\E6C.OBJ+obj\E6D.OBJ+obj\wg3_compat.OBJ,out\EWEPNT.DLL,out\EWEPNT.MAP,%BC5%\LIB\CW32MTI.LIB+%BC5%\LIB\IMPORT32.LIB+%WGDEV%\LIB\wgserver.lib+%WGDEV%\LIB\galgsbl.lib+%WGDEV%\LIB\galme.lib,EWEPNT.DEF
if errorlevel 1 exit /b 1
if exist EWEPNT.MSG %WGDEV%\BIN\WGSMSX.EXE EWEPNT.MSG
echo Built out\EWEPNT.DLL
