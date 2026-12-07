@echo off
setlocal enabledelayedexpansion

::============================================
::Ä¿Â¼



SET EXE=duires
SET DIR=%CD%
SET ZIP_FILE=%CD%\duires.zip

::============================================




SET "DST=%CD%\´ò°ü"
md "%DST%"

SET SRC=%CD%

SET NAP=atsbig
xcopy  %SRC%\%NAP%\*						%DST%\%NAP%  /E /I /Y

SET NAP=atsres
xcopy  %SRC%\%NAP%\*						%DST%\%NAP%  /E /I /Y

SET NAP=atsserver
xcopy  %SRC%\%NAP%\*						%DST%\%NAP%  /E /I /Y

SET NAP=OCC
xcopy  %SRC%\%NAP%\*						%DST%\%NAP%  /E /I /Y


SET NAP=platform
xcopy  %SRC%\%NAP%\*						%DST%\%NAP%  /E /I /Y

SET NAP=S1
xcopy  %SRC%\%NAP%\*						%DST%\%NAP%  /E /I /Y


SET NAP=TestXml
xcopy  %SRC%\%NAP%\*						%DST%\%NAP%  /E /I /Y

SET NAP=skin
xcopy  %SRC%\%NAP%\*						%DST%\%NAP%  /E /I /Y

SET NAP=SceneSet
xcopy  %SRC%\%NAP%\*						%DST%\%NAP%  /E /I /Y



SET NAP=xml
xcopy  %SRC%\%NAP%\*						%DST%\%NAP%  /E /I /Y


::del /Q *.zip

::CALL  duires.bat
::CALL  duires_server.bat


::CD /D "%DST%"

::CALL  %DST%\zip.bat
::CALL  %DST%\zip_duires_server.bat

::CD /D "%CD%"

::echo "É¾³ý"%DST%

::rd /s /q "%DST%"




pause




