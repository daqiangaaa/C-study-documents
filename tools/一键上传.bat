@echo off
chcp 936 >nul
setlocal enabledelayedexpansion
title 题解一键上传
cls
echo ==============================================
echo               题 解 一 键 上 传
echo ==============================================
echo.

rem ============ 1. 找到仓库根目录 ============
set "HERE=%~dp0"
if "%HERE:~-1%"=="\" set "HERE=%HERE:~0,-1%"
set "ROOT="
cd /d "%HERE%\.." 2>nul
if exist ".git\" set "ROOT=%CD%"
if not defined ROOT (
    cd /d "%HERE%" 2>nul
    if exist ".git\" set "ROOT=%CD%"
)
if not defined ROOT (
    echo [错误] 没找到 .git 仓库目录。
    echo        请把本脚本放在仓库的 tools\ 文件夹里，再双击运行。
    echo.
    goto :end_fail
)
cd /d "%ROOT%"

rem ============ 2. 环境检查 ============
where git >nul 2>nul
if errorlevel 1 goto :no_git

set "REMOTE="
for /f "delims=" %%r in ('git remote get-url origin 2^>nul') do set "REMOTE=%%r"
if not defined REMOTE (
    echo [错误] 这个仓库没有配置 origin 远程。
    echo        正常克隆下来的仓库不会这样，可能是 .git 目录不完整。
    echo.
    goto :end_fail
)

set "BR="
for /f "delims=" %%b in ('git rev-parse --abbrev-ref HEAD 2^>nul') do set "BR=%%b"
if not defined BR set "BR=main"

set "GNAME="
for /f "delims=" %%n in ('git config user.name 2^>nul') do set "GNAME=%%n"
set "GMAIL="
for /f "delims=" %%m in ('git config user.email 2^>nul') do set "GMAIL=%%m"

echo [仓库] %ROOT%
echo [远程] %REMOTE%
echo [分支] %BR%
if not defined GNAME (
    echo.
    echo [提醒] 还没设置提交者名字，提交记录里的作者会是空的。
    echo        执行一次就行：git config --global user.name "你的名字"
)
if not defined GMAIL (
    echo [提醒] 还没设置提交邮箱：git config --global user.email "你的邮箱"
)
echo.

rem ============ 3. 找还没归档的草稿 ============
echo [1/3] 找最近改动过、还没归档的 .c / .cpp ...
set "NEWEST="
set "NEWT="
set "NEWSZ="
for /r "%ROOT%" %%D in (.) do call :scan "%%D"
set "STATE=%ROOT%\.git\一键上传_状态.txt"

if not defined NEWEST goto :no_draft

rem 同一份文件（大小、时间都没变）处理过一次就不再打扰
set "STPATH="
set "STSIZE="
set "STTIME="
if exist "%STATE%" (
    set /a LN=0
    for /f "usebackq delims=" %%L in ("%STATE%") do (
        set /a LN+=1
        if !LN!==1 set "STPATH=%%L"
        if !LN!==2 set "STSIZE=%%L"
        if !LN!==3 set "STTIME=%%L"
    )
)
if "!NEWEST!"=="!STPATH!" if "!NEWSZ!"=="!STSIZE!" if "!NEWT!"=="!STTIME!" (
    echo   这份草稿上次处理过了，跳过。
    goto :no_draft
)

rem 已经被 git 管着的文件不算草稿
set "REL=!NEWEST:%ROOT%\=!"
set "REL=!REL:.\=!"
git ls-files --error-unmatch "!REL!" >nul 2>nul
if not errorlevel 1 (
    echo   没有新草稿，继续。
    goto :no_draft
)

echo.
echo   发现一份草稿：!REL!
for %%E in ("!NEWEST!") do set "EXT=%%~xE"
echo.
set "NAME="
set /p "NAME=   归档成 solutions\ 里的哪个名字？[直接回车 = 不归档]: "
if "!NAME!"=="" (
    echo   跳过归档。
    goto :save_state
)
if not exist "solutions\" mkdir "solutions" >nul 2>nul
set "DEST=solutions\!NAME!!EXT!"
if exist "!DEST!" (
    set "OVR="
    set /p "OVR=   !DEST! 已存在，覆盖吗？[Y/N]: "
    if /i not "!OVR!"=="Y" (
        echo   跳过归档。
        goto :save_state
    )
)
copy /y "!NEWEST!" "!DEST!" >nul 2>nul
if errorlevel 1 (
    echo   [错误] 复制失败：文件可能正被打开，或名字里有特殊字符。
    goto :after_draft
)
echo   已归档：!DEST!

:save_state
> "%STATE%" (
    echo(!NEWEST!
    echo(!NEWSZ!
    echo(!NEWT!
)

:after_draft
:no_draft
echo.

rem ============ 4. 提交 ============
echo [2/3] 提交改动 ...
git add -A >nul 2>nul
git diff --cached --quiet >nul 2>nul
if errorlevel 1 (
    set "MSG="
    set /p "MSG=这次改了什么？[直接回车 = 自动写日期]: "
    if "!MSG!"=="" set "MSG=更新 %date% %time%"
    git commit -m "!MSG!" >nul 2>nul
    if errorlevel 1 (
        echo   [错误] 提交失败。
        echo          多半是没设置 user.name / user.email，见上面的提醒。
        goto :end_fail
    )
    echo   已提交：!MSG!
) else (
    echo   工作区是干净的，没有新改动可提交。
)
echo.

rem ============ 5. 推送 ============
echo [3/3] 推送到远程仓库 ...
git push origin HEAD
if errorlevel 1 (
    echo.
    echo   第一次没推成功，先把远程的新内容合并进来再试一次...
    git pull --rebase --autostash origin "!BR!"
    git push origin HEAD
    if errorlevel 1 goto :push_fail
)
echo.
echo ==============================================
echo   全部完成！去看看：%REMOTE%
echo ==============================================
echo.
pause
exit /b 0

rem ---------------- 子过程 ----------------
:scan
set "D=%~1"
if not "!D:\.git=!"=="!D!" goto :eof
if not "!D:\solutions=!"=="!D!" goto :eof
if not "!D:\obj=!"=="!D!" goto :eof
if not "!D:\bin=!"=="!D!" goto :eof
set "D=%~1"
for %%S in ("!D!\*.c" "!D!\*.cpp") do (
    if exist "%%~S" (
        if not defined NEWT (
            set "NEWEST=%%~S"
            set "NEWT=%%~tS"
            set "NEWSZ=%%~zS"
        ) else (
            if "%%~tS" GTR "!NEWT!" (
                set "NEWEST=%%~S"
                set "NEWT=%%~tS"
                set "NEWSZ=%%~zS"
            )
        )
    )
)
goto :eof

:no_git
echo [错误] 这台电脑上还没有装 Git。
echo.
echo   1. 打开 https://git-scm.com/download/win 下载安装包
echo   2. 双击安装，一路点 Next 即可（默认选项就行）
echo   3. 装完重新双击本脚本
echo.
goto :end_fail

:push_fail
echo ==============================================
echo   推送失败。常见原因只有三个：
echo     1. 还没登录 GitHub：第一次推送会弹浏览器，按提示授权即可
echo     2. 网络不通：关掉 VPN / 代理再试一次
echo     3. 远程有新提交：重新双击本脚本，它会自动合并后重推
echo ==============================================
goto :end_fail

:end_fail
echo.
pause
exit /b 1
