# SmartStore – C++ Inventory & Sales Management System

A console-based portfolio project built with C++17. It helps a small shop manage products, stock and sales.

## Features
- Add, view, search, update and delete products (CRUD)
- Record sales and automatically reduce stock
- Prevent sales when stock is insufficient
- View sales history with date and totals
- Business dashboard: product count, stock units, stock value and sales revenue
- Low-stock report (5 or fewer items)
- Save data in local text files so records remain after closing the program
- Input validation for common invalid values

## Concepts demonstrated
Object-oriented programming, structures, classes, vectors, functions, file handling, input validation, searching, calculations and modular source files.

## Requirements
- C++ compiler supporting C++17 (g++ recommended)
- VS Code (optional)

## Compile and run
Open a terminal in this folder and run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Store.cpp -o SmartStore
./SmartStore
```

On Windows PowerShell:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Store.cpp -o SmartStore.exe
.\SmartStore.exe
```

The program creates `products.txt` and `sales.txt` in the current working directory. Keep these files with the program to retain your data.

## Suggested portfolio description
**SmartStore – Inventory & Sales Management System (C++):** Developed a console-based shop management application using OOP and file handling. Implemented product CRUD operations, sales processing, automatic stock updates, sales history, low-stock alerts and a business dashboard.

## Future improvements
- Add user login and role-based access
- Export reports to CSV
- Add monthly sales analysis and best-selling product reports
- Connect to a database such as MySQL
- Build a graphical user interface
