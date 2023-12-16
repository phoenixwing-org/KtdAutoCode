@echo off
setlocal enabledelayedexpansion

set rootDir=%KT_ROOT%/kt/viewer
set includeDir=!rootDir!/include

echo =====export to !includeDir!=====
:: check and create !includeDir!
if not exist !includeDir! (
   mkdir -p !includeDir!
)

:: copy files
echo export KtdAutoCodeItf\public\*.h
copy "KtdAutoCodeItf\public\*.h" "!includeDir!" /y

echo export config\*.json to debug
copy "config\*.json" "!rootDir!/config" /y

echo export image\*.svg
copy "image\*.*" "!rootDir!/image" /y 