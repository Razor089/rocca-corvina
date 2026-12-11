@echo off
rem Compila Le Segrete di Rocca Corvina (serve inform6.exe 6.36 o successivo)
inform6 -G -Cu $DICT_WORD_SIZE=12 +language_name=forgialingua +include_path=src\,lib\inform612\,lib\forgialingua\ src\rocca.inf rocca.ulx
pause
