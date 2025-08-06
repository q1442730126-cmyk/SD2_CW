
Library 6.0 - Command-Line Library Management System
====================================================

Build (MinGW example):
    g++ -Ilogic6 -Iui6 -Iapp6 app6/entry.cpp logic6/*.cpp ui6/*.cpp -o Library6.exe

Features:
 - Student & Admin login
 - Admin can register books, borrow, return, view/export fines
 - Students can borrow/return books, view borrowed list, pay fines, leave feedback
 - Simple colorized CLI UI
 - CSV persistence for all data
