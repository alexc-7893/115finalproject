# Final Project — Store Inventory and Multi-Batch Pricing System

## 1. Project Overview

This project implements a command-line store inventory management system using C (C11).

The system supports product management, inventory tracking, shopping cart operations, checkout, promotions, free gift selection, and data persistence.

## 2. Features

- **Inventory Management:** Import stock from files and manage products with multiple inventory batches.
- **Price Management:** Set and update product selling prices.
- **Shopping Carts:** Create carts and add products with quantity tracking.
- **Checkout:** Calculate subtotals, apply promotions, and deduct inventory using FIFO.
- **Free Gifts:** Select eligible products as free gifts based on the specified pricing rules.
- **Financial Reports:** Track revenue, cost of goods sold, gift costs, and profit.
- **Data Persistence:** Save system data to files and restore it using LOAD.

## 3. Project Structure

| File | Description |
|---|---|
| `main.c` | Reads commands and coordinates program execution. |
| `store.c` | Implements system initialization, memory management, product operations, shopping carts, promotions, queries, and reports. |
| `checkout.c` | Implements checkout, price calculation, FIFO inventory deduction, and free gift selection. |
| `file.c` | Implements stock importing, saving, and loading system data. |
| `store.h` | Defines data structures, constants, and function declarations. |
| `Makefile` | Defines the source files and compilation rules. |

## 4. Data Structures

The program uses dynamically allocated linked lists to manage products and inventory batches.

- **Product:** Stores product information and maintains a linked list of inventory batches.
- **Batch:** Stores batch ID, quantity, unit cost, and a pointer to the next batch.
- **CartItem:** Stores a product pointer and its quantity in a shopping cart.
- **Cart:** Maintains the items belonging to a shopping cart.
- **Promotion:** Stores the current promotion configuration.
- **System:** Maintains the inventory, carts, promotion settings, batch ID counter, and financial totals.

Dynamic memory is managed using `malloc()` and `free()`.

## 5. Compilation

The project uses GCC and GNU Make.

Run the following command in the project directory:

```bash
make
```

The executable is generated as:

```bash
./inventory
```

## 6. Execution

The program reads commands from standard input until the `QUIT` command is received.

For example:

```bash
./inventory < input.txt > output.txt
```

## 7. Testing

The program was tested using the public test checker provided with the assignment.

To compile the checker:

```bash
gcc checker.c -o checker
```

To execute the public tests:

```bash
./checker
```

### Public Test Results

| Test | Result |
|---|---|
| P01 | PASS |
| P02 | PASS |
| P03 | PASS |
| P04 | PASS |
| P05 | PASS |
| P06 | PASS |
| P07 | PASS |
| P08 | PASS |
| P09 | PASS |
| P10 | PASS |

**Final Result: 10 / 10 public tests passed.**

## 8. Development Environment

- Programming Language: C11
- Compiler: GCC
- Build Tool: GNU Make
- Platform: Linux x86-64
- Libraries: C Standard Library

## 9. Additional Documentation

For detailed implementation explanations, design decisions, testing analysis, encountered problems, solutions, and AI usage disclosure, please refer to `report.pdf`.