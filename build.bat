@echo off
REM 清理构建目录
rmdir /s /q "E:\ceaserzhao\cppcraft\build" 2>nul
mkdir "E:\ceaserzhao\cppcraft\build"
cd /d "E:\ceaserzhao\cppcraft\build"

REM 设置Visual Studio环境变量
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=x86 -host_arch=x86

REM 配置CMake
cmake .. -G "Visual Studio 17 2022" -A Win32 -DCMAKE_TOOLCHAIN_FILE="E:/vcpkg/scripts/buildsystems/vcpkg.cmake"

REM 构建项目
msbuild cppcraft.sln /p:Configuration=Release /p:Platform=Win32

REM 检查构建结果
if exist "Release\cppcraft.exe" (
    echo Build completed successfully!
    echo Executable location: Release\cppcraft.exe
) else (
    echo Build failed!
    pause
)
