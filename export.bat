@echo off
:: set folder1
set folder1=%KT_INCLUDES%\include
echo export to %folder1%
:: check and create folder1
if not exist %folder1% (
   mkdir -p %folder1%
)

:: copy files
echo export KtdAutoCodeItf\public\*.h
copy "KtdAutoCodeItf\public\*.h" "%folder1%" /y

echo export config\*.json to debug
copy "config\*.json" "%KT_ROOT%\debug\x64\config" /y

echo export image\*.svg
copy "image\*.*" "%KT_ROOT%\debug\x64\image" /y 