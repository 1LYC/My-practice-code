@echo off
setlocal enabledelayedexpansion
::============================================


SET DIR=%CD%\´ò°ü
SET ZIP_FILE=%CD%\duires_sceneset.zip

"C:\Program Files\WinRAR\WinRAR.exe" a -afzip  -ep1 "%ZIP_FILE%" "%DIR%\SceneSet"	
"C:\Program Files\WinRAR\WinRAR.exe" a -afzip  -ep1 "%ZIP_FILE%" "%DIR%\xml"	





