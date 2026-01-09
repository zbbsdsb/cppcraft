# 清理并创建构建目录
Remove-Item -Path "E:\ceaserzhao\cppcraft\build" -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Path "E:\ceaserzhao\cppcraft\build" -Force

# 进入构建目录
Set-Location -Path "E:\ceaserzhao\cppcraft\build"

# 配置CMake，明确指定编译器和工具链
cmake .. -G Ninja `
    -DCMAKE_C_COMPILER="C:/Program Files (x86)/Microsoft Visual Studio/2022/BuildTools/VC/Tools/MSVC/14.44.35207/bin/Hostx86/x86/cl.exe" `
    -DCMAKE_CXX_COMPILER="C:/Program Files (x86)/Microsoft Visual Studio/2022/BuildTools/VC/Tools/MSVC/14.44.35207/bin/Hostx86/x86/cl.exe" `
    -DCMAKE_TOOLCHAIN_FILE="E:/vcpkg/scripts/buildsystems/vcpkg.cmake"

# 构建项目
ninja

# 显示结果
if ($LASTEXITCODE -eq 0) {
    Write-Host "Build completed successfully!" -ForegroundColor Green
} else {
    Write-Host "Build failed!" -ForegroundColor Red
}