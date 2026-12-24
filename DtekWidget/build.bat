@echo off
cd /d "%~dp0"
cl /nologo /O2 /TC main.c /Fe:dtek-widget.exe /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib d2d1.lib dwrite.lib winhttp.lib dxguid.lib uuid.lib ole32.lib windowscodecs.lib
