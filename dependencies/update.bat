@echo off
git -C "%~dp0.." submodule update --init --remote || exit /b 1
git -C "%~dp0union\union-api" submodule update --init --recursive
