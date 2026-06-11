@echo off
REM YouTube Download Script for Windows
REM Usage: download.bat <youtube_url> <target_dir> [cookies_file]

setlocal enabledelayedexpansion

if "%~2"=="" (
    echo Usage: %0 ^<youtube_url^> ^<target_dir^> [cookies_file]
    echo Example: %0 https://www.youtube.com/shorts/xxx .\videos .\cookies.txt
    exit /b 1
)

set "VIDEO_URL=%~1"
set "TARGET_DIR=%~2"
set "COOKIES_FILE=%~3"

echo ========================================
echo   YouTube Download Script
echo ========================================

REM 创建目标目录
if not exist "%TARGET_DIR%" mkdir "%TARGET_DIR%"

REM 检查 yt-dlp
where yt-dlp >nul 2>&1
if %errorlevel% neq 0 (
    echo [WARNING] yt-dlp 未安装，正在安装...
    pip install -U "yt-dlp[default]" --pre
)

REM 检查 Node.js
where node >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] Node.js 未安装，请先安装 Node.js
    echo 下载地址: https://nodejs.org/
    exit /b 1
)

REM 构建 cookies 参数
set "COOKIES_ARG="
if defined COOKIES_FILE (
    if exist "%COOKIES_FILE%" (
        set "COOKIES_ARG=--cookies "%COOKIES_FILE%""
        echo 使用 cookies: %COOKIES_FILE%
    )
)

if not defined COOKIES_ARG (
    if exist "%TARGET_DIR%\www.youtube.com_cookies.txt" (
        set "COOKIES_ARG=--cookies "%TARGET_DIR%\www.youtube.com_cookies.txt%""
        echo 使用 cookies: %TARGET_DIR%\www.youtube.com_cookies.txt
    ) else if exist "%TARGET_DIR%\cookies.txt" (
        set "COOKIES_ARG=--cookies "%TARGET_DIR%\cookies.txt%""
        echo 使用 cookies: %TARGET_DIR%\cookies.txt
    ) else (
        echo [WARNING] 未找到 cookies 文件，尝试从浏览器提取...
        set "COOKIES_ARG=--cookies-from-browser chrome"
    )
)

REM 下载视频
echo.
echo [INFO] 开始下载...
echo ----------------------------------------

yt-dlp %COOKIES_ARG% --js-runtimes node --merge-output-format mp4 -o "%TARGET_DIR%\%%(title)s.%%(ext)s" "%VIDEO_URL%"

if %errorlevel% equ 0 (
    echo.
    echo ========================================
    echo   [SUCCESS] 下载完成！
    echo ========================================
    dir /b "%TARGET_DIR%\*.mp4" 2>nul
) else (
    echo.
    echo [ERROR] 下载失败
    exit /b 1
)

endlocal
