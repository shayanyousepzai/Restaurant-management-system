# Restaurant Management System

> **University 3rd End-Semester Project**  
> **Course:** BSC301 — Object Oriented Programming with C++  
> **Roll Number:** 2025-354-032

A beginner-friendly restaurant POS desktop application built with C++11 and Qt Widgets. It demonstrates menu selection, cart management, 5% GST calculation, and receipt confirmation. Order data stays in memory and is cleared when the app closes.

## Screenshots

### Main window

![Restaurant app main window](screenshots/main-window.png)

### Sample order and totals

![Sample cart with two burgers and one pizza; subtotal ₹490, GST ₹25, total ₹515](screenshots/sample-order.png)

### Receipt dialog

![Receipt showing the sample order and final total](screenshots/receipt.png)

## Menu

| Item | Price |
| --- | ---: |
| Burger | ₹120 |
| Pizza | ₹250 |
| Sandwich | ₹100 |
| French Fries | ₹90 |
| Cold Coffee | ₹110 |

Add items, adjust quantities with **+ / −**, remove rows, and generate a receipt. GST is calculated at 5% and rounded to the nearest rupee. **Complete Order** clears the cart after confirmation; **Cancel** retains it.

## Requirements

- Windows 10/11
- Qt 5.15.2 for MinGW 8.1 64-bit
- MinGW 8.1 64-bit compiler
- C++11

## Build in PowerShell / VS Code

Open a terminal in the project folder and set the tool paths:

```powershell
$env:Path = "C:\Qt\Tools\mingw810_64\bin;C:\Qt\5.15.2\mingw81_64\bin;" + $env:Path
qmake RestaurantManagement.pro
mingw32-make -j4
.\build\release\RestaurantManagement.exe
```

The source project consists of `main.cpp`, `mainwindow.h`, `mainwindow.cpp`, and `RestaurantManagement.pro`. The source repository omits build output; build the application locally with the commands above.

## Verification

Built with Qt 5.15.2 and MinGW 8.1 using `-std=gnu++11`. GUI verification covered all five menu items, quantity increase/decrease, removal, empty-cart validation, billing, receipt cancellation, and completing/clearing an order. For all five menu items once each, the expected calculation is subtotal ₹670, GST ₹34, total ₹704.


