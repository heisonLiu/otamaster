@echo off
setlocal enabledelayedexpansion

set PATH=D:\mingw64\bin;%PATH%
cd /d "e:\workshop\code\otaMaster\otamaster"

echo Building OTA Master Framework...
echo.

REM Collect all source files
set SRCS=src\main.cpp
set SRCS=!SRCS! src\core\ota_context.cpp
set SRCS=!SRCS! src\core\condition_engine.cpp
set SRCS=!SRCS! src\core\policy_engine.cpp
set SRCS=!SRCS! src\utils\logger.cpp
set SRCS=!SRCS! src\utils\time_util.cpp
set SRCS=!SRCS! src\states\idle_state.cpp
set SRCS=!SRCS! src\states\checking_state.cpp
set SRCS=!SRCS! src\states\downloading_state.cpp
set SRCS=!SRCS! src\states\wait_download_confirm_state.cpp
set SRCS=!SRCS! src\states\verifying_state.cpp
set SRCS=!SRCS! src\states\wait_install_confirm_state.cpp
set SRCS=!SRCS! src\states\installing_state.cpp
set SRCS=!SRCS! src\states\paused_state.cpp
set SRCS=!SRCS! src\states\rollback_state.cpp
set SRCS=!SRCS! src\states\error_state.cpp
set SRCS=!SRCS! src\states\done_state.cpp
set SRCS=!SRCS! src\states\cancelled_state.cpp
set SRCS=!SRCS! src\dto\mapper\versioned_mapper.cpp
set SRCS=!SRCS! src\dto\mapper\v1_mapper.cpp
set SRCS=!SRCS! src\pki_sdk\pki_sdk_mock.cpp
set SRCS=!SRCS! src\http\http_client.cpp
set SRCS=!SRCS! src\security\signature_manager.cpp
set SRCS=!SRCS! src\protocol\protocol_manager.cpp
set SRCS=!SRCS! src\report\report_service.cpp
set SRCS=!SRCS! src\core\error_listener.cpp
set SRCS=!SRCS! src\utils\storage_manager.cpp

g++ -std=c++17 -Wall -Wextra -I. %SRCS% -o output\ota_master.exe 2>&1

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful!
    echo Output: output\ota_master.exe
) else (
    echo.
    echo Build FAILED! See errors above.
)
