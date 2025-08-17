@echo off
cd dist
g++.exe "..\\AutoCode Main.cpp" -o "Main(Cpp).exe"
gcc.exe "..\\AutoCode Main.c" -o "Main(C).exe"
cd ..
@REM pyinstaller --windowed --name="AutoCode Config" --strip --onedir --upx-dir="D:\Program\UPX5.0.2" "src/AutoCode Config.py"
pyinstaller "AutoCode Config.spec"
rd /s /q build
cd dist/"AutoCode Config"
move * ..\
move *.* ..\
xcopy /e /i /h * ..\
cd ..
rd /s /q "AutoCode Config"
rd "AutoCode Config"