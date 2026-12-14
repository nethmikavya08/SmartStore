# 🏪 SmartStore – Inventory & Sales Management System

A C++ Console-Based Inventory and Sales Management System designed to help small store owners manage products, track sales, monitor stock levels, and view business performance efficiently.

---

## 📌 About the Project

**SmartStore** is a simple inventory and sales management application developed using C++. It provides essential features for managing store operations through a menu-driven console interface.

The system allows users to manage product information, record sales transactions, track available stock, and monitor business performance through a business dashboard.

## ✨ Key Features

### 📦 Product Management
- Add new products.
- View all available products.
- Search products using Product ID.
- Update existing product details.
- Delete products.

### 💰 Sales Management
- Record new sales transactions.
- Automatically calculate total sales amounts.
- Automatically update product stock after a sale.
- View complete sales history.

### 📊 Business Dashboard
- View total product types.
- Check total available stock units.
- Calculate current stock value.
- View total sales revenue.
- Check the number of recorded sales.
- Monitor low-stock products.

### ⚠️ Low-Stock Report
- Identify products with 5 or fewer items.
- Monitor stock availability.
- Display products that need restocking.

### 💾 Data Management
- Save product information in `products.txt`.
- Save sales records in `sales.txt`.
- Load previously saved data when the application starts.
- Maintain records using file handling.

## 🛠️ Technologies Used

- **Programming Language:** C++
- **Concepts:** Object-Oriented Programming (OOP)
- **Data Structures:** Vectors and Structures
- **File Handling:** Text File Storage
- **Libraries:** iostream, iomanip, fstream, sstream, vector, algorithm, chrono

## 📂 Project Structure

```text
SmartStore/
│
├── main.cpp
├── Store.h
├── Store.cpp
├── products.txt
├── sales.txt
└── README.md
```

## ⚙️ How to Run the Project

### Step 1: Clone the Repository

```bash
git clone YOUR_GITHUB_REPOSITORY_LINK
```

### Step 2: Open the Project Folder

```bash
cd SmartStore
```

### Step 3: Compile the Program

```bash
g++ main.cpp Store.cpp -o SmartStore
```

### Step 4: Run the Application

**Windows:**
```bash
.\SmartStore.exe
```

**Linux / macOS:**
```bash
./SmartStore
```

*Note: Make sure a C++ compiler (such as GCC) is installed.*

## 🖥️ Main Menu

```text
============================================
       SMARTSTORE - INVENTORY & SALES
============================================
1. Add product
2. View all products
3. Search product
4. Update product
5. Delete product
6. Record a sale
7. View sales history
8. Business dashboard
9. Low-stock report
0. Save and exit
--------------------------------------------
Enter your choice:
```

## 🎯 Learning Outcomes

Through this project, I practiced and improved my knowledge of:

- C++ Programming
- Object-Oriented Programming
- Classes and Objects
- Functions and Structures
- Vectors and Data Management
- File Handling
- Input Validation
- Problem-Solving Skills

## 👩‍💻 Developer

**Nethmi Kavya Gunawardhana**

BICT Undergraduate  
University of Vavuniya, Sri Lanka

---

⭐ If you find this project interesting, feel free to explore the repository!
