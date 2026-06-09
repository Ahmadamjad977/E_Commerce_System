# E-Commerce System (C++ Console Application)

## Overview

This is a console-based E-Commerce System developed in C++ using Object-Oriented Programming (OOP) and File Handling.
The system includes user authentication (login/register), product management, customer management, and order processing.

All data is stored in text files for permanent storage.

---

## Features

### User Authentication

* User Registration
* User Login
* Credential validation using file storage

### Product Management

* Add Product
* View Products
* Manage stock and pricing

### Customer Management

* Add Customer
* View Customers
* Store customer records in file

### Order Processing

* Place Order
* Stock validation before order confirmation
* Automatic stock update after purchase
* Order history stored in file

---

## Technologies Used

* C++
* Object-Oriented Programming (OOP)
* File Handling
* Vectors (STL)
* Console-based interface

---

## Files Used

* users.txt → stores login credentials
* products.txt → stores product details
* customers.txt → stores customer data
* orders.txt → stores order records

All files are automatically created and updated during program execution.

---

## Program Flow

1. User starts the program
2. Choose:

   * Register (new user)
   * Login (existing user)
3. After successful login:

   * Access E-Commerce menu
4. Perform operations:

   * Add/View Products
   * Add Customers
   * Place Orders

---

## Menu Options

1. Add Product
2. View Products
3. Add Customer
4. Place Order
5. Exit

---

## How to Compile

```bash
g++ main.cpp -o ecommerce
```

---

## How to Run

### Windows

```bash
ecommerce.exe
```

### Linux / macOS

```bash
./ecommerce
```

---

## Concepts Demonstrated

* Classes and Objects
* Encapsulation
* File Handling (Read/Write/Append)
* Vectors (Dynamic Arrays)
* Menu-driven programming
* Basic Authentication System
* Inventory management logic

---
