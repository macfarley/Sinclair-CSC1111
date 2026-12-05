// Mac McCoy
// CSC 1111 - Mac's Frozen Yogurt POS
// Transaction history, management reporting, and inventory are not implemented.

// Error reporting, numeric validation, and file creation.
#include <cerrno>
#include <cmath>
#include <cstdio>
// Random numbers and string/error utilities.
#include <cstdlib>
#include <cstring>
// System time and file paths.
#include <ctime>
#include <filesystem>
// File and console input/output, numeric formatting, and limits.
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
// String parsing and exception handling.
#include <sstream>
#include <stdexcept>
#include <string>
// Dynamic collections of ingredients, orders, and sales.
#include <vector>

using namespace std;

// Data structures

// Configured prices, included weights, tax, and allowable waste.
struct BusinessRules
{
    double smallPrice;
    double mediumPrice;
    double largePrice;
    double smallIncludedWeight;
    double mediumIncludedWeight;
    double largeIncludedWeight;
    double additionalOunceRate;
    double taxRate;
    double allowableWastePercent;
};

// A flavor or topping and its configured production cost.
struct Ingredient
{
    string name;
    string type;
    double productionCost;
};

// One selected topping and its number of 1 oz scoops.
struct ToppingSelection
{
    Ingredient topping;
    int scoops;
};

// A customer order, including its assigned number, date, and weights.
struct Order
{
    int orderNumber;
    string date;
    string cupSize;
    Ingredient flavor;
    vector<ToppingSelection> toppings;
    double expectedWeight;
    double actualWeight;
};

// Planned per-sale financial summary for management reporting.
struct SaleSummary
{
    int orderNumber;
    string date;
    double revenue;
    double cost;
    double profit;
};

// Planned report date and sales selected since the last successful report.
struct ReportBatch
{
    string reportDate;
    vector<SaleSummary> sales;
};

// ========================================================
// PROJECT IMPLEMENTATION ROADMAP
// ========================================================
//
// Completed:
// - Load business rules and ingredients.
// - Select an order, calculate its total, and simulate its final weight.
// - Assign an order number and generate a customer receipt.
//
// In progress:
// - Customer orders do not yet save transactions.
// - Reporting structures and function declarations are design placeholders.
//
// Remaining work (recommended order):
// 1. Define production-cost units and a complete transaction file format.
// 2. Implement calculateOrderCost() and saveTransaction().
// 3. Implement loadSalesHistory() and report checkpoint/batch helpers.
// 4. Implement generateManagerReport() and the test-order loader.
// 5. Add inventory tracking, then define and implement waste analysis.
//
// Weight variance alone is not a measurement of actual inventory waste.
//
// ========================================================

// Implemented interfaces

// Reads ingredients.txt into ingredients; returns false on file or data errors.
bool loadIngredients(vector<Ingredient>& ingredients);

// Returns the charge for order under rules; throws on invalid or excessive values.
double calculateOrderTotal(const Order& order, const BusinessRules& rules);

// Writes order and total to a new receipt; returns false on file errors.
bool generateReceipt(const Order& order, double total);

// Advances the saved orderNumber after a receipt; returns false on file errors.
bool incrementOrderNumber(int orderNumber);

// Planned reporting and transaction interfaces (not yet implemented)

// Reads sales history into sales; returns success or failure.
bool loadSalesHistory(vector<SaleSummary>& sales);

// Loads the last reported order into lastReportedOrderNumber; returns success.
bool loadLastReportedOrderNumber(int& lastReportedOrderNumber);

// Selects sales after the checkpoint into batch; returns success or failure.
bool selectUnreportedSales(const vector<SaleSummary>& sales,
                           int lastReportedOrderNumber, ReportBatch& batch);

// Saves the report checkpoint lastReportedOrderNumber; returns success or failure.
bool saveLastReportedOrderNumber(int lastReportedOrderNumber);

// Returns the production cost for order once cost units are defined.
double calculateOrderCost(const Order& order);

// Saves order to salesHistory.txt; returns success or failure.
bool saveTransaction(const Order& order);

// Returns a planned variance percentage for expectedWeight and actualWeight.
// Zero and underweight behavior is undecided; variance is not inventory waste.
double calculateWaste(double expectedWeight, double actualWeight);

// Ingredient configuration
bool loadIngredients(vector<Ingredient>& ingredients)
{
    ifstream input("ingredients.txt");
    if (!input)
    {
        cerr << "Error: could not open ingredients.txt.\n";
        return false;
    }

    vector<Ingredient> loaded;
    string line;
    int lineNumber = 0;
    while (getline(input, line))
    {
        ++lineNumber;
        size_t last = line.find_last_not_of(" \t\r\n");
        if (last == string::npos)
        {
            continue;
        }

        vector<string> fields;
        istringstream row(line);
        string field;
        while (getline(row, field, ','))
        {
            size_t first = field.find_first_not_of(" \t\r\n");
            size_t end = field.find_last_not_of(" \t\r\n");
            fields.push_back(first == string::npos
                                 ? ""
                                 : field.substr(first, end - first + 1));
        }

        if (line[last] == ',' || fields.size() != 3 || fields[0].empty() ||
            (fields[1] != "Yogurt Flavor" && fields[1] != "Topping"))
        {
            cerr << "Error: invalid ingredient on line " << lineNumber
                 << " of ingredients.txt.\n";
            return false;
        }

        Ingredient ingredient{};
        ingredient.name = fields[0];
        ingredient.type = fields[1];
        istringstream valueStream(fields[2]);
        string extra;
        if (!(valueStream >> ingredient.productionCost) || (valueStream >> extra) ||
            !isfinite(ingredient.productionCost) || ingredient.productionCost < 0)
        {
            cerr << "Error: invalid ingredient cost on line "
                 << lineNumber << " of ingredients.txt.\n";
            return false;
        }

        for (const Ingredient& existing : loaded)
        {
            if (existing.name == ingredient.name)
            {
                cerr << "Error: duplicate ingredient " << ingredient.name
                     << " on line " << lineNumber << " of ingredients.txt.\n";
                return false;
            }
        }
        loaded.push_back(ingredient);
    }

    if (input.bad())
    {
        cerr << "Error: could not read ingredients.txt.\n";
        return false;
    }
    if (loaded.empty())
    {
        cerr << "Error: ingredients.txt contains no ingredients.\n";
        return false;
    }

    ingredients = loaded;
    return true;
}

// Returns a simulated final weight for expectedWeight; throws if it is too small.
double simulateFinalWeight(double expectedWeight)
{
    if (!isfinite(expectedWeight) || expectedWeight < 0.99)
    {
        throw invalid_argument("Expected weight must be at least 0.99 ounces.");
    }

    double variance = ((rand() % 199) - 99) / 100.0;
    return expectedWeight + variance;
}

// Loads businessRules.txt into rules; returns false on file or validation errors.
bool loadBusinessRules(BusinessRules& rules)
{
    ifstream input("businessRules.txt");
    if (!input)
    {
        cerr << "Error: could not open businessRules.txt.\n";
        return false;
    }

    struct RuleEntry
    {
        string name;
        double* value;
        bool found;
    };

    // map rule names to struct entries for easy lookup
    RuleEntry entries[] = {
        {"SMALL_PRICE", &rules.smallPrice, false},
        {"MEDIUM_PRICE", &rules.mediumPrice, false},
        {"LARGE_PRICE", &rules.largePrice, false},
        {"SMALL_INCLUDED_WEIGHT", &rules.smallIncludedWeight, false},
        {"MEDIUM_INCLUDED_WEIGHT", &rules.mediumIncludedWeight, false},
        {"LARGE_INCLUDED_WEIGHT", &rules.largeIncludedWeight, false},
        {"ADDITIONAL_OUNCE_RATE", &rules.additionalOunceRate, false},
        {"TAX_RATE", &rules.taxRate, false},
        {"ALLOWABLE_WASTE_PERCENT", &rules.allowableWastePercent, false}
    };

    // read each line and match to entries
    string line;
    int lineNumber = 0;
    while (getline(input, line))
    {
        ++lineNumber;
        istringstream row(line);
        string name;
        if (!(row >> name))
        {
            continue;
        }

        double value;
        string extra;
        if (!(row >> value) || (row >> extra) || !isfinite(value) || value < 0)
        {
            cerr << "Error: invalid rule on line " << lineNumber
                 << " of businessRules.txt.\n";
            return false;
        }

        // try to match this line to a rule
        bool matched = false;
        for (RuleEntry& entry : entries)
        {
            if (entry.name == name)
            {
                if (entry.found)
                {
                    cerr << "Error: duplicate business rule " << name << ".\n";
                    return false;
                }
                *entry.value = value;
                entry.found = true;
                matched = true;
                break;
            }
        }
        if (!matched)
        {
            cerr << "Error: unknown business rule " << name << ".\n";
            return false;
        }
    }

    if (input.bad())
    {
        cerr << "Error: could not read businessRules.txt.\n";
        return false;
    }
    for (const RuleEntry& entry : entries)
    {
        if (!entry.found)
        {
            cerr << "Error: missing business rule " << entry.name << ".\n";
            return false;
        }
    }
    if (rules.taxRate > 1 || rules.allowableWastePercent > 100)
    {
        cerr << "Error: TAX_RATE must be at most 1 and "
             << "ALLOWABLE_WASTE_PERCENT must be at most 100.\n";
        return false;
    }
    return true;
}

// Menu and order workflow

// Displays the main menu; takes no inputs and returns no value.
void displayMainMenu()
{
    cout << "\nMAC'S FROZEN YOGURT POS\n"
         << "1. New Order\n"
         << "2. End Of Day Report\n"
         << "3. Yesterday's Sales (Generate Test Data)\n"
         << "4. Exit\n"
         << "Choice: ";
}

double calculateOrderTotal(const Order& order, const BusinessRules& rules)
{
    double basePrice;
    double includedWeight;
    if (order.cupSize == "Small")
    {
        basePrice = rules.smallPrice;
        includedWeight = rules.smallIncludedWeight;
    }
    else if (order.cupSize == "Medium")
    {
        basePrice = rules.mediumPrice;
        includedWeight = rules.mediumIncludedWeight;
    }
    else if (order.cupSize == "Large")
    {
        basePrice = rules.largePrice;
        includedWeight = rules.largeIncludedWeight;
    }
    else
    {
        throw invalid_argument("Unknown cup size.");
    }

    if (!isfinite(order.actualWeight) || order.actualWeight < 0)
    {
        throw invalid_argument("Actual weight must be nonnegative and finite.");
    }

    double extraWeight = order.actualWeight > includedWeight
                             ? order.actualWeight - includedWeight
                             : 0;
    double total = (basePrice + extraWeight * rules.additionalOunceRate)
                   * (1 + rules.taxRate);
    if (!isfinite(total))
    {
        throw overflow_error("Order total is too large to calculate.");
    }
    return total;
}

// Loads the next order number into orderNumber; returns false on file errors.
bool loadNextOrderNumber(int& orderNumber)
{
    ifstream input("currentOrderNumber.txt");
    if (!input)
    {
        cerr << "Error: could not open currentOrderNumber.txt.\n";
        return false;
    }

    int number;
    string extra;
    if (!(input >> number) || (input >> extra) || input.bad() ||
        number < 1 || number == numeric_limits<int>::max())
    {
        cerr << "Error: currentOrderNumber.txt must contain one positive "
             << "order number that can be incremented.\n";
        return false;
    }
    orderNumber = number;
    return true;
}

// Creates filename with contents without overwriting; returns false on file errors.
bool writeExclusiveFile(const string& filename, const string& contents)
{
    FILE* file = fopen(filename.c_str(), "wx");
    if (file == nullptr)
    {
        cerr << "Error: could not create " << filename << ": "
             << strerror(errno) << ".\n";
        return false;
    }

    bool written = fwrite(contents.data(), 1, contents.size(), file) == contents.size();
    int closeResult = fclose(file);
    if (!written || closeResult != 0)
    {
        cerr << "Error: could not write " << filename << ".\n";
        if (remove(filename.c_str()) != 0)
        {
            cerr << "Error: could not remove incomplete file " << filename
                 << ": " << strerror(errno) << ".\n";
        }
        return false;
    }
    return true;
}

bool generateReceipt(const Order& order, double total)
{
    ostringstream receipt;
    receipt << "MAC'S FROZEN YOGURT\n"
            << "Order number: " << order.orderNumber
            << "\nDate: " << order.date
            << "\nCup size: " << order.cupSize
            << "\nFlavor: " << order.flavor.name
            << "\nToppings:";
    if (order.toppings.empty())
    {
        receipt << " none\n";
    }
    else
    {
        receipt << '\n';
        for (const ToppingSelection& selection : order.toppings)
        {
            receipt << "- " << selection.topping.name << ": "
                    << selection.scoops << " scoop(s)\n";
        }
    }
    receipt << fixed << setprecision(2)
            << "Final weight: " << order.actualWeight << " oz\n"
            << "Customer total: $" << total << '\n';

    return writeExclusiveFile("customer receipt-" + to_string(order.orderNumber) + ".txt",
                              receipt.str());
}

bool incrementOrderNumber(int orderNumber)
{
    const string temporaryFile = "currentOrderNumber.txt.tmp";
    if (!writeExclusiveFile(temporaryFile, to_string(orderNumber + 1) + "\n"))
    {
        return false;
    }

    error_code error;
    filesystem::rename(temporaryFile, "currentOrderNumber.txt", error);
    if (error)
    {
        cerr << "Error: could not update currentOrderNumber.txt: "
             << error.message() << ".\n";
        if (remove(temporaryFile.c_str()) != 0)
        {
            cerr << "Error: could not remove " << temporaryFile << ": "
                 << strerror(errno) << ".\n";
        }
        return false;
    }
    return true;
}

// Displays the current selections in order; returns no value.
void displayOrderSummary(const Order& order)
{
    cout << "\nCURRENT ORDER\n"
         << "Size: " << (order.cupSize.empty() ? "(not selected)" : order.cupSize)
         << "\nFlavor: " << (order.flavor.name.empty() ? "(not selected)" : order.flavor.name)
         << "\nToppings:";
    if (order.toppings.empty())
    {
        cout << " none\n";
    }
    else
    {
        cout << '\n';
        for (const ToppingSelection& selection : order.toppings)
        {
            cout << "- " << selection.topping.name << ": "
                 << selection.scoops << " scoop(s)\n";
        }
    }
    if (!order.cupSize.empty())
    {
        cout << fixed << setprecision(2)
             << "Expected weight: " << order.expectedWeight << " oz\n";
    }
}

// Reads a menu choice into choice; returns false on EOF and sets -1 for invalid input.
bool readOrderChoice(int& choice)
{
    string line;
    if (!getline(cin, line))
    {
        cout << "\nOrder canceled; no sale was saved.\n";
        return false;
    }

    istringstream input(line);
    string extra;
    if (!(input >> choice) || (input >> extra))
    {
        choice = -1;
    }
    return true;
}

// Sets date from the machine's local clock; returns false on clock errors.
bool getLocalDate(string& date)
{
    time_t now = time(nullptr);
    if (now == static_cast<time_t>(-1))
    {
        cerr << "Error: could not read the system clock.\n";
        return false;
    }
    const tm* local = localtime(&now);
    char formatted[11];
    if (local == nullptr || strftime(formatted, sizeof(formatted), "%Y-%m-%d", local) == 0)
    {
        cerr << "Error: could not determine the local date.\n";
        return false;
    }
    date = formatted;
    return true;
}

// Runs order selection using ingredients and rules; writes a receipt on confirmation.
// Transaction saving is not implemented. Returns no value.
void createOrder(const vector<Ingredient>& ingredients, const BusinessRules& rules)
{
    vector<const Ingredient*> flavors;
    vector<const Ingredient*> toppings;
    for (const Ingredient& ingredient : ingredients)
    {
        if (ingredient.type == "Yogurt Flavor")
        {
            flavors.push_back(&ingredient);
        }
        else if (ingredient.type == "Topping")
        {
            toppings.push_back(&ingredient);
        }
    }
    if (flavors.empty())
    {
        cerr << "Error: at least one yogurt flavor is needed to create an order.\n";
        return;
    }

    while (true)
    {
        Order order{};
        int choice;
        while (order.cupSize.empty())
        {
            displayOrderSummary(order);
            cout << "Choose a cup size: 1. Small  2. Medium  3. Large\nChoice: ";
            if (!readOrderChoice(choice))
            {
                return;
            }
            if (choice == 1)
            {
                order.cupSize = "Small";
                order.expectedWeight = rules.smallIncludedWeight;
            }
            else if (choice == 2)
            {
                order.cupSize = "Medium";
                order.expectedWeight = rules.mediumIncludedWeight;
            }
            else if (choice == 3)
            {
                order.cupSize = "Large";
                order.expectedWeight = rules.largeIncludedWeight;
            }
            else
            {
                cout << "Please choose 1, 2, or 3.\n";
            }
        }

        while (order.flavor.name.empty())
        {
            displayOrderSummary(order);
            cout << "Choose a yogurt flavor:\n";
            for (size_t i = 0; i < flavors.size(); ++i)
            {
                cout << i + 1 << ". " << flavors[i]->name << '\n';
            }
            cout << "Choice: ";
            if (!readOrderChoice(choice))
            {
                return;
            }
            if (choice < 1 || static_cast<size_t>(choice) > flavors.size())
            {
                cout << "Please choose a listed flavor.\n";
                continue;
            }
            order.flavor = *flavors[choice - 1];
        }

        while (true)
        {
            displayOrderSummary(order);
            cout << "Choose a topping, or 0 to finish toppings:\n";
            for (size_t i = 0; i < toppings.size(); ++i)
            {
                cout << i + 1 << ". " << toppings[i]->name << '\n';
            }
            cout << "Choice: ";
            if (!readOrderChoice(choice))
            {
                return;
            }
            if (choice == 0)
            {
                break;
            }
            if (choice < 1 || static_cast<size_t>(choice) > toppings.size())
            {
                cout << "Please choose a listed topping or 0.\n";
                continue;
            }

            const Ingredient& topping = *toppings[choice - 1];
            ToppingSelection* existing = nullptr;
            for (ToppingSelection& selection : order.toppings)
            {
                if (selection.topping.name == topping.name)
                {
                    existing = &selection;
                    break;
                }
            }
            while (true)
            {
                displayOrderSummary(order);
                cout << "How many 1 oz scoops of " << topping.name << "? ";
                int scoops;
                if (!readOrderChoice(scoops))
                {
                    return;
                }
                if (scoops < 1 ||
                    (existing != nullptr && scoops > numeric_limits<int>::max() - existing->scoops) ||
                    !isfinite(order.expectedWeight + scoops))
                {
                    cout << "Please enter a valid positive scoop count.\n";
                    continue;
                }
                if (existing != nullptr)
                {
                    existing->scoops += scoops;
                }
                else
                {
                    order.toppings.push_back({topping, scoops});
                }
                order.expectedWeight += scoops;
                break;
            }
        }

        while (true)
        {
            displayOrderSummary(order);
            cout << "1. Confirm order  2. Restart  3. Cancel\nChoice: ";
            if (!readOrderChoice(choice))
            {
                return;
            }
            if (choice == 2)
            {
                cout << "Starting the order over.\n";
                break;
            }
            if (choice == 3)
            {
                cout << "Order canceled; no sale was saved.\n";
                return;
            }
            if (choice != 1)
            {
                cout << "Please choose 1, 2, or 3.\n";
                continue;
            }
            if (order.expectedWeight < 0.99)
            {
                cerr << "Error: expected weight must be at least 0.99 oz. "
                     << "Restart and add toppings, or correct the business rules.\n";
                continue;
            }
            if (!getLocalDate(order.date))
            {
                return;
            }
            if (!loadNextOrderNumber(order.orderNumber))
            {
                return;
            }
            order.actualWeight = simulateFinalWeight(order.expectedWeight);
            try
            {
                double total = calculateOrderTotal(order, rules);
                if (!generateReceipt(order, total))
                {
                    return;
                }
                string receiptName = "customer receipt-" + to_string(order.orderNumber) + ".txt";
                if (!incrementOrderNumber(order.orderNumber))
                {
                    cerr << "Error: " << receiptName
                         << " was saved, but the next order number was not updated. "
                         << "Resolve this before processing another order.\n";
                    return;
                }
                cout << fixed << setprecision(2)
                     << "\nORDER CONFIRMED\nOrder number: " << order.orderNumber
                     << "\nDate: " << order.date
                     << "\nFinal weight: " << order.actualWeight << " oz"
                     << "\nCustomer total: $" << total
                     << "\nReceipt saved: " << receiptName
                     << "\nTransaction history is not implemented yet.\n";
            }
            catch (const overflow_error& error)
            {
                cerr << "Error: " << error.what() << '\n';
            }
            return;
        }
    }
}

// Reporting menu placeholder

// Reports that management reporting for rules is not implemented; returns no value.
void generateManagerReport(const BusinessRules&)
{
    cout << "The management report is not implemented yet; no report was generated.\n";
}

// Loads configuration and runs the menu; returns a process status.
int main()
{
    // seed random number generator
    srand(static_cast<unsigned int>(time(nullptr)));

    // load business rules from text file
    BusinessRules rules{};
    if (!loadBusinessRules(rules))
    {
        return 1;
    }

    vector<Ingredient> ingredients;
    if (!loadIngredients(ingredients))
    {
        return 1;
    }

    cout << "Yogurt flavors:\n";
    for (const Ingredient& ingredient : ingredients)
    {
        if (ingredient.type == "Yogurt Flavor")
        {
            cout << "- " << ingredient.name << '\n';
        }
    }

    cout << "\nToppings:\n";
    for (const Ingredient& ingredient : ingredients)
    {
        if (ingredient.type == "Topping")
        {
            cout << "- " << ingredient.name << '\n';
        }
    }

    // main menu loop
    string choice;

    while (true)
    {
        displayMainMenu();
        if (!getline(cin, choice))
        {
            cout << "\nGoodbye!\n";
            break;
        }

        switch (choice.size() == 1 ? choice[0] : '\0')
        {
        case '1':
            createOrder(ingredients, rules);
            break;
        case '2':
            generateManagerReport(rules);
            break;
        case '3':
            cout << "Yesterday's sales are not implemented yet; "
                 << "no test data was loaded.\n";
            break;
        case '4':
            cout << "Manager's Note: Shut down POS after generating sales report.\n";
            return 0;
        default:
            cout << "Please enter 1, 2, 3, or 4.\n";
        }
    }

    return 0;
}