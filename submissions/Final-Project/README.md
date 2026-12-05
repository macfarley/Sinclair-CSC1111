# Mac's Frozen Yogurt POS

## Project Description

A frozen yogurt point-of-sale and management analytics project developed for
CSC 1111. This is a **work in progress**, not a complete point-of-sale system:
customer orders produce numbered receipts but are not saved to sales history.

## Features

| Feature | Status |
| --- | --- |
| File-based business rules and ingredient configuration | Implemented |
| Customer order selection, weight-based total, and receipt | Implemented; transaction saving remains |
| Sales history tracking and management reports | Planned |
| Inventory tracking, variance monitoring, and waste analysis | Planned |
| Simulated-day test-order loader | Planned; input data provided |

## Build and Run

From this directory, compile and run with a C++17 compiler:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic MacMcCoyFinalProject.cpp -o yogurt-pos
./yogurt-pos
```

In Visual Studio, add the source file to a console project. Run the program
with this directory as its working directory so the program can find its
input files.

## Project Files

- `MacMcCoyFinalProject.cpp`: rules and ingredient loaders, order and receipt,
  weight simulator, menu, and planned function declarations.
- `businessRules.txt`: editable prices, weights, tax rate, and waste limit.
  The program reads and validates this file when it starts.
- `ingredients.txt`: sample business-only ingredient data. Each flavor or
  topping row contains `name,type,production cost`; types are `Yogurt Flavor`
  or `Topping`. Names must be unique and costs nonnegative. Blank lines are
  allowed. Invalid or empty files cause an error and stop the program.
  Older four-field topping rows must have their selling-price field removed.
- `currentOrderNumber.txt`: the next order number, initially 1001; updated
  after a receipt is saved.
- `salesHistory.txt`: initially empty; completed transactions will be appended.
- `testOrders.txt`: 100 sample order inputs for a future test-data loader.
- `customer receipt-<order number>.txt`: customer receipt for each confirmed order.
- `ManagerReport_<first>_<last>.txt`: planned output for each report batch.
- `lastReportedOrderNumber.txt`: planned checkpoint; not created or used yet.
- `.gitignore`: excludes local binaries, generated receipts, and planned reports
  and checkpoints. The counter and sales history are versioned starter files;
  review their contents before staging changes.

For this course project, keep the source, README, configuration, and sample
data together in `Final-Project/`. Generated receipts and reports belong in
the working directory but should stay out of version control. If the project
grows, consider separating source, tests, and runtime data in a later change.

The customer should see the final product weight and price, not ingredient
costs. The employee enters the scoop quantities.

The two swirl options are currently named flavor entries, not combinations
tracked against their component flavors. Their sample costs assume equal parts;
component inventory tracking remains to be designed. All ingredient production
costs are sample values and can be edited in `ingredients.txt`. They are not
customer prices.

## Program Flow

### Customer workflow

Choose a cup size and flavor, then select toppings and their 1 oz scoop counts.
The current order is displayed throughout; selecting the same topping again
adds to its scoops. Choose 0 when finished adding toppings, then confirm the
order, restart, or cancel. Ending input also cancels the order.

On confirmation, the order uses the machine's local date (`YYYY-MM-DD`),
simulates the final weight, and displays the customer total rounded to cents.
Expected weight is the cup's included weight plus one ounce per topping scoop.
The total is the cup base price plus the charge for actual weight above the
included weight, with tax applied to that subtotal. Toppings are not charged
separately by scoop. The program writes `customer receipt-<order number>.txt`
in the working directory, then advances the next order number. Canceled and
restarted orders do neither. Transactions are not yet saved to sales history.

Existing receipts are never overwritten. If a receipt is saved but the next
order number cannot be updated, the program reports the problem and leaves
the receipt in place. Inspect the receipt and counter and resolve the mismatch
before processing another order. An interrupted counter update may also leave
`currentOrderNumber.txt.tmp`; inspect and resolve it before retrying.

### Manager workflow

The End Of Day Report and Yesterday's Sales menu options currently display
placeholders. No manager report, test-order import, inventory tracking, or
waste analysis is performed.

## Data Structures

- `BusinessRules`: configured cup prices, included weights, tax, and limits.
- `Ingredient`: a flavor or topping and its production cost.
- `ToppingSelection`: a topping and its number of 1 oz scoops.
- `Order`: selections, date, order number, expected weight, and final weight.
- `SaleSummary`: planned per-sale revenue, cost, and profit summary.
- `ReportBatch`: planned report date and selected unreported sales.

## Current Project Status

**Completed:** configuration loading, ingredient display, order selection,
weight simulation, total calculation, local dates, numbering, and receipts.

**In progress:** customer orders produce receipts, but no transactions are
recorded; reporting structures and function declarations are placeholders.

**Remaining:** define production-cost units and a transaction format;
implement cost calculation and transaction saving; read sales history and
implement report checkpoints and reports; load the test orders; then add
inventory and waste analysis.

## Test order data

`testOrders.txt` describes one simulated day of orders. Each non-comment line
has the format `cup size|flavor|topping:scoops[;topping:scoops...]`, with one
to four distinct toppings and one to three scoops per topping. Lines beginning
with `#` are comments. Ingredient names match `ingredients.txt`; flavors and
toppings are intentionally not equally popular.

The file contains inputs only, not saved transactions or expected report
results. A future loader should assign the intended sales date and pass each
order through the same numbering, calculations, weight simulation, inventory,
and transaction-saving workflow as a customer order. It should then use the
normal manager-report workflow. Loading and reporting this data are not yet
implemented, and this file does not itself verify the report.

## Business Rules

| Rule | Value |
| --- | ---: |
| Small / medium / large base price | $4.00 / $6.00 / $8.00 |
| Small / medium / large included weight | 5 / 7 / 9 oz |
| Additional ounce rate | $0.50 |
| Tax rate | 7.5% |
| Allowable waste | 15% |

Edit `businessRules.txt` to change these values without recompiling. Each nonblank line must contain one rule name and one nonnegative number, separated by whitespace. All nine names must appear exactly once; unknown names and extra values are errors. `TAX_RATE` is a fraction (0.0725 means 7.25%) and
must be at most 1. `ALLOWABLE_WASTE_PERCENT` is a percentage (15 means 15%) and must be at most 100. If the file cannot be read or is invalid, the program reports the error and exits. Restart the program after editing the file.

The order workflow uses the loaded prices, weights, additional ounce rate, and
tax rate. The manager report remains a placeholder.

## Order Variance Simulation

`simulateFinalWeight()` adds a random variance from -0.99 to +0.99 ounces
in 0.01-ounce steps to the expected weight. The program seeds `rand()` once
at startup. The expected weight must be finite and at least 0.99 ounces so
the simulated weight cannot be negative; invalid inputs raise an exception.

The receipt records the simulated weight after confirmation.
Weight variance can support an eventual waste estimate, but it does not
measure actual discarded food or identify waste by ingredient.

## Planned workflow

The order workflow implements selection, confirmation, weight simulation,
total calculation, numbering, and receipt creation. To complete the workflow:

1. Append each confirmed transaction to sales history. A canceled or restarted order must not create a transaction.
2. For an end-of-day report, select all sales not included in an earlier successful report and calculate totals, ingredient rankings, and waste from expected versus actual weight.

## Planned report batches

The report batch is based on **unreported orders**, not calendar-day filtering. It can span dates, and multiple batches can be reported on the same day. The report date is the date the report is generated; each sale still needs its own date in the sales history.

When implemented, each report will show the report date, first and last included order numbers, corresponding first and last receipt filenames, order count, revenue, cost, and profit. For example, a batch containing orders 1001 through 1017 would produce `ManagerReport_1001_1017.txt`, referring
to `customer receipt-1001.txt` through `customer receipt-1017.txt`. If order numbers have gaps, the report must also list the included order numbers so the range does not imply that every number belongs to the batch. The report describes expected receipt names; it does not verify that those files exist.

The planned checkpoint `lastReportedOrderNumber.txt` records the last order included in a successfully saved report. Initialize it to 1000 only for a new installation starting with order 1001. Select subsequent sales with order numbers greater than the checkpoint, including sales from earlier dates.
Sales history must have unique, strictly increasing order numbers so advancing the checkpoint cannot skip an older order. When there are no unreported sales, show a message and create no report or checkpoint change.

Never overwrite an existing report. Save the report successfully before
advancing the checkpoint; if saving or updating the checkpoint fails, report
the error. Before creating a report, check for any existing report whose
order range overlaps the proposed batch, even if later sales would give the
new report a different filename. If one exists, stop and require recovery;
this avoids duplicating a report after an interruption between writing it and
updating the checkpoint. Re-running after a successful report with no new
sales creates nothing. These persistence and recovery steps are design
requirements, not implemented behavior.

The proposed four-column sales record (order number, revenue, cost, profit)
is not enough for dates, ingredient rankings, or waste. Extend it
to include the transaction date, flavor, topping quantities, expected weight,
and actual weight. Preserve the business-rule rates and ingredient costs used
for each sale as well, so later configuration changes do not change past
results. Choose and document an unambiguous file format before implementing
the reader and writer.

## Decisions to finish before implementing calculations

- Define the units of flavor and topping production costs.
- Define whether reported revenue and profit include sales tax.
- Define how to calculate waste percentage from daily expected and actual
  weights, including zero expected weight and underweight orders.
- Define how popularity, topping profit, and lowest sales are ranked and how
  ties are handled. Overall weight variance alone cannot identify waste for
  individual ingredients.

The function declarations are a starting point and may need parameters or
return types adjusted as these decisions are made.
