@echo off
rem Compila Le Segrete di Rocca Corvina (serve inform6.exe 6.36 o successivo)
inform6 -G -Cu $DICT_WORD_SIZE=12 +language_name=italian +include_path=src\,lib\inform611\,lib\infit25\ src\rocca.inf rocca.ulx
pause
