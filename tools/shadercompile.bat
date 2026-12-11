@echo off

if "%~2"=="" (
    echo Usage: compile.bat ^<shader_file^> ^<stage^>
    exit /b 1
)

set ROOT=%~dp0..
set SHADER=%ROOT%\resource\shaders\%~1
set OUTPUT=%ROOT%\resource\shaders\spirv

if not exist "%OUTPUT%" mkdir "%OUTPUT%"

slangc "%SHADER%" ^
    -stage %~2 ^
    -target spirv ^
    -profile spirv_1_6 ^
    -o "%OUTPUT%\%~n1.spv"

if errorlevel 1 exit /b 1

echo Compiled: %SHADER%
echo Output: %OUTPUT%\%~n1.spv
