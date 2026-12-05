# Mac's Frozen Yogurt POS

A C++ point-of-sale system created for CSC 1111.

The program lets employees create frozen-yogurt orders, generate receipts,
track topping inventory, save sales between runs, and create end-of-day
management reports. Business settings such as prices, tax rates, inventory
levels, and operating costs are loaded from text files.

## Features

- Create customer orders
- Select cup sizes, flavors, and toppings
- Track topping inventory across sales
- Generate customer receipts
- Save transaction history
- Generate end-of-day manager reports
- Import simulated sales for testing
- Analyze product popularity and weight variance
- Calculate revenue, costs, gross profit, and net profit

## Files Used

### Input files

| File | Purpose |
| --- | --- |
| `businessRules.txt` | Prices, tax, inventory, and overhead settings |
| `ingredients.txt` | Available flavors and toppings |
| `currentOrderNumber.txt` | Next available order number |
| `salesHistory.txt` | Saved transaction history |
| `testOrders.txt` | Optional batch of test sales |

### Output files

| File | Purpose |
| --- | --- |
| `customer-receipt-####.txt` | Customer receipt |
| `ManagerReport_####_####.txt` | End-of-day report |
| `lastReportedOrderNumber.txt` | Report checkpoint |

## Program Flow

![Flowchart](image.png)

PDF Version: [FroYo-Flowchart.pdf](FroYo-Flowchart.pdf)

At startup, the program loads business rules and ingredients, displays menu
items, and opens the main menu:

1. New Order
2. End Of Day Report
3. Yesterday's Sales
4. Exit

Yesterday's Sales uses the orders in `testOrders.txt`, saves them as real
transactions, and generates a report. It also creates receipts and uses
topping inventory, so use a separate working copy when testing.

### Order workflow

The employee selects a cup size and yogurt flavor, adds toppings and scoop
counts, then reviews the order. They can confirm, restart, cancel, or change
the toppings.

When an order is confirmed, the program assigns the current date, simulates a
final weight, generates a receipt, saves the transaction, and advances the
order number. Canceled orders are not saved.

## Inventory Tracking

Each topping starts with a configurable inventory amount from
`businessRules.txt`. Inventory is calculated from the complete sales history,
which acts as the inventory ledger instead of a separate inventory file.

Each topping scoop uses one ounce. The program prevents orders that exceed
available stock, and inventory carries across program restarts.

## Manager Reports

The End Of Day Report processes sales not already included in a previous
report. It includes:

- Revenue, production cost, gross profit, and net profit
- Cup size popularity and flavor usage
- Topping usage and top/least popular items
- Weight variance analysis

Reports are saved as `ManagerReport_firstOrder_lastOrder.txt`.

## Program Structure

The source file is organized into functional sections:

- **Utilities:** formatting, dates, validation, and helper functions
- **File management:** reading and writing receipts, reports, settings, and
  transaction history
- **Inventory:** stock calculations and validation
- **Order processing:** customer workflow and pricing
- **Reporting:** management analytics and report generation
- **Main menu:** application startup and menu control

## Future Improvements

- Topping restocking
- Yogurt inventory tracking
- Ingredient-level waste tracking
- Monthly and yearly reporting
- Employee accounts
- Additional menu items per order
- Named Specials, pre-loaded items

## Reflection

This project started as a simple frozen yogurt register. The main goal was to
let an employee create an order, calculate a price, and print a receipt. As
development continued, I found opportunities to make the system behave more
like a real point-of-sale application.

The project grew to include persistent transaction history, inventory
tracking, management reporting, popularity rankings, overhead costs, and
weight variance analysis. Each feature affected how information needed to be
stored so future reports could use it.

One source of inspiration was my experience working in correctional
facilities in Texas. Many daily operations relied on older DOS-based software
that focused on reliability rather than appearance. Those systems were
text-based, file-driven, and straightforward to use. This project follows a
similar approach: it stores information in plain text files that can be
inspected directly rather than using a database.

The biggest lesson for me was how important data design is. Small decisions
made early in development affected what the program could report later. By
the end of the semester, it had grown from a simple register into a small
business-management tool for tracking sales, inventory, profitability, and
customer trends.  I may continue to add features, but the project is already
longer than I originally intended.