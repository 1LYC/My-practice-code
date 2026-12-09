@echo off
setlocal enabledelayedexpansion
::============================================


SET DIR=%CD%\´ò°ü
SET ZIP_FILE=%CD%\duires_server.zip

"C:\Program Files\WinRAR\WinRAR.exe" a -afzip  -ep1 "%ZIP_FILE%" "%DIR%\atsserver"	
"C:\Program Files\WinRAR\WinRAR.exe" a -afzip  -ep1 "%ZIP_FILE%" "%DIR%\xml"	
"C:\Program Files\WinRAR\WinRAR.exe" a -afzip  -ep1 "%ZIP_FILE%" "%DIR%\skin"





