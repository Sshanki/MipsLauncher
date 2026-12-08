@echo off
rem Mips Launcher - Windows builder.
rem Builds the launcher (Release, MSVC), then produces in dist\:
rem   MipsLauncher-Windows-Portable-<version>.zip   (portable, settings next to the exe)
rem   MipsLauncher-Setup-<version>.exe              (installer, needs NSIS: winget install NSIS.NSIS)
rem
rem Settings (override with environment variables before running):
rem   QT_DIR     Qt kit, default E:\Qt\6.8.3\msvc2022_64
rem   JAVA_HOME  JDK 17, default Temurin 17
rem   BUILD_DIR  build folder, default <repo>\..\build
setlocal EnableExtensions

set "PATH=%SystemRoot%\System32;%SystemRoot%;%SystemRoot%\System32\WindowsPowerShell\v1.0;C:\Program Files (x86)\Microsoft Visual Studio\Installer;C:\Program Files\Git\cmd;%PATH%"

set "REPO=%~dp0.."
for %%I in ("%REPO%") do set "REPO=%%~fI"
if not defined QT_DIR set "QT_DIR=E:\Qt\6.8.3\msvc2022_64"
if not defined JAVA_HOME set "JAVA_HOME=C:\Program Files\Eclipse Adoptium\jdk-17.0.21.10002-hotspot"
if not defined BUILD_DIR set "BUILD_DIR=%REPO%\..\build"
set "DIST=%REPO%\..\dist"
set "VERSION=1.0"

for /f "usebackq delims=" %%V in (`vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%V"
if not exist "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" set "VSDIR=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools"
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul || (echo [!] Visual Studio C++ tools not found & exit /b 1)
set "PATH=%JAVA_HOME%\bin;C:\Program Files\CMake\bin;C:\Program Files (x86)\NSIS;C:\Program Files\NSIS;%LOCALAPPDATA%\Microsoft\WinGet\Links;%PATH%"

echo === [1/4] Configure
cmake -U "Launcher_*_URL" -S "%REPO%" -B "%BUILD_DIR%" -G Ninja -DCMAKE_BUILD_TYPE=Release ^
  "-DCMAKE_PREFIX_PATH=%QT_DIR%" -DLauncher_QT_VERSION_MAJOR=6 -DLauncher_APP_BINARY_NAME=mipslauncher ^
  "-DLauncher_UPDATER_GITHUB_REPO=" "-DLauncher_BUILD_PLATFORM=Windows" ^
  "-DCMAKE_TOOLCHAIN_FILE=%REPO%/cmake/vcpkg/scripts/buildsystems/vcpkg.cmake" || exit /b 1

echo === [2/4] Build
taskkill /IM mipslauncher.exe /F >nul 2>&1
cmake --build "%BUILD_DIR%" -j 8 || exit /b 1

echo === [3/4] Install (bundle Qt and dependencies)
if exist "%DIST%" rmdir /s /q "%DIST%"
mkdir "%DIST%"
cmake --install "%BUILD_DIR%" --prefix "%DIST%\install" || exit /b 1

echo === Portable zip
xcopy /e /i /q /y "%DIST%\install" "%DIST%\portable" >nul
cmake --install "%BUILD_DIR%" --prefix "%DIST%\portable" --component portable || exit /b 1
powershell -NoProfile -Command "Compress-Archive -Path '%DIST%\portable\*' -DestinationPath '%DIST%\MipsLauncher-Windows-Portable-%VERSION%.zip' -Force" || exit /b 1

echo === [4/4] Installer
where makensis >nul 2>&1
if errorlevel 1 (
  echo [i] NSIS not found - installer skipped. Install it with: winget install NSIS.NSIS
  goto done
)
rem The installer script expects NSIS plugins next to the install folder; NScurl (VC++ runtime download) is optional.
if exist "%REPO%\..\NSISPlugins" xcopy /e /i /q /y "%REPO%\..\NSISPlugins" "%DIST%\NSISPlugins" >nul
pushd "%DIST%\install"
makensis -NOCD "%BUILD_DIR%\program_info\win_install.nsi" || (popd & exit /b 1)
popd
move /y "%DIST%\MipsLauncher-Setup.exe" "%DIST%\MipsLauncher-Setup-%VERSION%.exe" >nul

:done
echo.
echo Done. Output: %DIST%
dir /b "%DIST%\*.zip" "%DIST%\*.exe" 2>nul
endlocal
