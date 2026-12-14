@echo off
cd /d "%~dp0"
where cl >nul 2>nul && goto build
set "VSW=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSW%" goto nocl
for /f "usebackq delims=" %%i in (`"%VSW%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS goto nocl
call "%VS%\VC\Auxiliary\Build\vcvars32.bat" >nul
:build
if not exist build mkdir build
set SRC=Assignment\Canvas.cpp Assignment\Grid.cpp Assignment\CircleRasterizer.cpp Assignment\CircleFitter.cpp Assignment\GridCanvas.cpp
for %%P in (Problem1 Problem2) do cl /nologo /EHsc /MD /DWIN32 /DGLUT_DISABLE_ATEXIT_HACK /Fobuild\ /Febuild\%%P.exe %SRC% Assignment\%%P.cpp /link /LIBPATH:Assignment
copy /Y Assignment\glut32.dll build >nul
goto :eof
:nocl
echo C++ compiler not installed.
