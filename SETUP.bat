@echo off
setlocal DisableDelayedExpansion
set "DATA_DIR=%~dp0utils"

if not exist "%DATA_DIR%\" mkdir "%DATA_DIR%"
if not exist "%DATA_DIR%\" (
    >&2 echo Could not create "%DATA_DIR%".
    goto :failed
)

for %%F in (input.txt test.txt output.txt) do (
    if exist "%DATA_DIR%\%%F\" (
        >&2 echo Expected a file at "%DATA_DIR%\%%F" but found a directory.
        goto :failed
    )
    if not exist "%DATA_DIR%\%%F" (
        type nul >> "%DATA_DIR%\%%F"
        if errorlevel 1 (
            >&2 echo Could not create "%DATA_DIR%\%%F".
            goto :failed
        )
    )
)
exit /b 0

:failed
exit /b 1
