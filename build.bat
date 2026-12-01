@echo off

rem Usage: build.bat <day> [release] [test]
rem Builds with -Od by default, -O2 when "release" is given.
rem "test" defines TEST, so a day file can switch to its test input.
rem The options can be given in any order.
set opt=-Od
set defs=
set mode=real input
for %%a in (%2 %3) do (
    if /i "%%a"=="release" set opt=-O2
    if /i "%%a"=="test" (
        set defs=-DTEST
        set mode=TEST input
    )
)
echo [build] day %1, %opt%, %mode%

set c_opts=-nologo -c -Zi %opt% -std:c++latest -EHsc -Fo./obj/ -TP -I./include/
set lnk_opts=/NOLOGO /DEBUG /LIBPATH:./libs/

cl %c_opts% ./src/main.cpp ./src/day%1.cpp -DDAY=%1 %defs%

link.exe %lnk_opts% ./obj/main.obj ./obj/day%1.obj ^
    /OUT:aoc2026.exe
