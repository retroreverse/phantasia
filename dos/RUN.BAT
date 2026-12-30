@echo off
b:\bin\bcc @E2.CFG E2.C > E2.LOG
b:\bin\bcc @E3.CFG E3.C > E3.LOG
b:\bin\bcc @E9.CFG D09.C > D09.LOG
b:\bin\bcc @E4.CFG E4.C > E4.LOG
b:\bin\bcc @E5.CFG E5.C > E5.LOG
b:\bin\bcc @E6A.CFG E6A.C > E6A.LOG
b:\bin\bcc @E6B.CFG E6B.C > E6B.LOG
b:\bin\bcc @E6C.CFG E6C.C > E6C.LOG
b:\bin\bcc @E6D.CFG E6D.C > E6D.LOG
b:\bin\implib GALIMP.LIB MAJORBBS.DEF > GALIMP.LOG
b:\bin\implib GSBLIMP.LIB GALGSBL.DEF > GSBLIMP.LOG
b:\bin\tlink @BUILD.LNK > LINK.LOG
if errorlevel 1 goto failed
echo 0 > LINK.RC
goto done
:failed
echo 1 > LINK.RC
:done
exit
