@echo off
setlocal
cd /d "C:\rrxx\rrxx-recomp\build\dev-release-opt" || exit /b 1
set "RR_OPEN_TEST=1"
if exist "..\..\logs\ai_grapple.tsv" copy /y "..\..\logs\ai_grapple.tsv" "..\..\logs\ai_grapple_previous.tsv" >nul
if exist "..\..\logs\ai_grapple_states.tsv" copy /y "..\..\logs\ai_grapple_states.tsv" "..\..\logs\ai_grapple_states_previous.tsv" >nul
if exist "..\..\logs\hmove_allhits.tsv" copy /y "..\..\logs\hmove_allhits.tsv" "..\..\logs\hmove_allhits_previous.tsv" >nul
start "" "rrxx-camera9.exe" --vsync=true --game_data_root "C:\rrxx\rrxx_data\extraido" --log_file "C:\rrxx\rrxx-recomp\logs\camera9_test.log"
