RESTAURANT MANAGEMENT SYSTEM
===========================

University 3rd End-Semester Project
Course: BSC301 Object Oriented Programming with C++
Roll Number: 2025-354-032

ABOUT
-----
Beginner-friendly restaurant POS application using C++11 and Qt Widgets.
Food order data is stored in memory and clears when the program exits.

BUILD REQUIREMENTS
------------------
- Qt 5.15.2 for MinGW 8.1 64-bit
- MinGW 8.1 64-bit compiler
- Visual Studio Code or Qt Creator

BUILD IN VS CODE / POWERSHELL
-----------------------------
Open this folder in VS Code and open a PowerShell terminal. Add the Qt tools
to PATH for this terminal, then configure and build:

    $env:Path = "C:\Qt\Tools\mingw810_64\bin;C:\Qt\5.15.2\mingw81_64\bin;" + $env:Path
    qmake RestaurantManagement.pro
    mingw32-make -j4

Run the newly built app:

    .\build\release\RestaurantManagement.exe

USING THE APP
-------------
Use Add to Cart to add a menu item. The + and - buttons adjust quantity; x
removes an item. The app calculates a 5% GST (rounded to the nearest rupee).
Generate Bill opens a receipt. Complete Order confirms and clears the cart;
Cancel leaves the cart intact. Orders are temporary and are cleared when the
app closes.

FILES
-----
main.cpp starts the Qt app.
mainwindow.h declares the main window and its cart functions.
mainwindow.cpp creates the GUI and implements menu, billing, and receipt logic.
RestaurantManagement.pro defines the qmake project and C++11 build setup.
README.md has the screenshot gallery and a fuller project overview.

This GitHub repository contains the source code. Build it with the commands
above to create the executable on your computer.

