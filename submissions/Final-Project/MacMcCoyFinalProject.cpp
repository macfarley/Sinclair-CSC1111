// Mac McCoy
// CSC 1111 - Mac's Frozen Yogurt POS
// Customer orders, durable sales, and management reports use text files.

// Needed a lot of standard library stuff.
// Algorithms and containers.
#include <algorithm>
#include <map>
#include <set>
#include <utility>
#include <vector>
// Numeric utilities and validation.
#include <cmath>
#include <cstdlib>
#include <limits>
// File and filesystem operations.
#include <cstdio>
#include <filesystem>
#include <fstream>
// Console input/output and formatting.
#include <iomanip>
#include <iostream>
#include <sstream>
// Strings and exceptions.
#include <cstring>
#include <stdexcept>
#include <string>
// Time and date functions.
#include <ctime>
// Error reporting.
#include <cerrno>
using namespace std;

// Constants and configuration.
constexpr double MIN_EXPECTED_WEIGHT_OUNCES = 0.99;
constexpr char SALES_RECORD_VERSION[] = "S1";
// Struct definitions.
// These are the prices, weights, stock, and overhead settings.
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
    double startingToppingInventory;
    double dailyLaborCost;
    double dailyRentAllocation;
    double dailyUtilitiesCost;
    double dailyMaintenanceCost;
};
// Each menu item has a name, type, and production cost.
struct Ingredient
{
    string name;
    string type;
    double productionCost;
};
// A topping choice stores the ingredient and scoop count.
struct ToppingSelection
{
    Ingredient topping;
    int scoops;
};
// An order holds the customer's choices and serving weights.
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
// This keeps the prices and costs from when the sale happened.
struct SaleSummary
{
    Order order;
    double yogurtWeight;
    double basePrice;
    double additionalRate;
    double taxRate;
    long long subtotalCents;
    long long totalCents;
    long long costCents;
};
// A batch groups the sales included in one report.
struct ReportBatch
{
    string reportDate;
    vector<SaleSummary> sales;
};
// These totals feed the management report.
struct ReportTotals
{
    map<string, long long> cupSizes;
    map<string, double> flavors;
    map<string, long long> toppings;
    set<string> newSalesDates;
    vector<pair<string, long long>> rankedCupSizes;
    vector<pair<string, double>> rankedFlavors;
    vector<pair<string, long long>> rankedToppings;
    string leastPopularFlavor;
    string leastPopularTopping;
    long long revenueCents = 0;
    long long productionCostCents = 0;
    long long grossProfitCents = 0;
    long long laborCents = 0;
    long long rentCents = 0;
    long long utilitiesCents = 0;
    long long maintenanceCents = 0;
    long long dailyOverheadCents = 0;
    long long overheadCents = 0;
    long long netProfitCents = 0;
    double expectedWeight = 0;
    double actualWeight = 0;
    double weightVariance = 0;
    double variancePercent = 0;
};
// These are the choices at order confirmation.
enum class OrderAction
{
    Confirm,
    Restart,
    Cancel,
    ChangeToppings
};
// Function prototypes.
string formatMoney(long long cents);
bool moneyToCents(double amount, long long& cents);
bool addCents(long long value, long long& total);
bool isValidDate(const string& date);
bool getLocalDate(string& date);
bool getYesterdayDate(string& date);
double simulateFinalWeight(double expectedWeight);
bool flavorComponents(const string& name, vector<string>& components);
bool writeExclusiveFile(const string& filename, const string& contents);
bool replaceTextFile(const string& filename, const string& contents);
bool loadNextOrderNumber(int& orderNumber);
bool incrementOrderNumber(int orderNumber);
// This loads and validates pricing, weights, stock, and overhead.
bool loadBusinessRules(BusinessRules& rules);
// This loads the flavors and toppings from the menu file.
bool loadIngredients(vector<Ingredient>& ingredients);
void writeSale(ostream& output, const SaleSummary& sale);
// This reads and validates the saved transactions.
bool loadSalesHistory(vector<SaleSummary>& sales);
bool loadLastReportedOrderNumber(int& lastReportedOrderNumber);
bool saveLastReportedOrderNumber(int lastReportedOrderNumber);
bool validateCheckpoint(int checkpoint, const vector<SaleSummary>& sales);
bool checkSaleNumber(int orderNumber, const vector<SaleSummary>& sales);
bool saveTransaction(const SaleSummary& sale, const BusinessRules& rules);
bool getStartingToppingOunces(const BusinessRules& rules, long long& ounces);
bool calculateToppingInventory(const vector<SaleSummary>& sales,
                               const BusinessRules& rules,
                               map<string, long long>& inventory);
long long toppingStock(const string& name, const map<string, long long>& inventory,
                       const BusinessRules& rules);
bool availableForOrder(const string& name, const Order& order,
                       const map<string, long long>& inventory,
                       const BusinessRules& rules, long long& available);
bool checkToppingInventory(const Order& order, const vector<SaleSummary>& sales,
                           const BusinessRules& rules);
void getCupValues(const Order& order, const BusinessRules& rules,
                  double& basePrice, double& includedWeight);
double calculateOrderSubtotal(const Order& order, const BusinessRules& rules);
double calculateOrderTotal(const Order& order, const BusinessRules& rules);
bool prepareSale(const Order& order, const BusinessRules& rules,
                 const vector<Ingredient>& ingredients, SaleSummary& sale);
bool generateReceipt(const Order& order, long long totalCents);
void displayOrderSummary(const Order& order);
bool readOrderChoice(int& choice);
bool selectCupSize(Order& order, const BusinessRules& rules);
bool selectFlavor(Order& order, const vector<const Ingredient*>& flavors);
// This collects topping selections while checking inventory.
bool selectToppings(Order& order, const vector<const Ingredient*>& toppings,
                    const map<string, long long>& inventory,
                    const BusinessRules& rules);
// This loads and validates the sample orders.
bool loadTestOrders(const vector<Ingredient>& ingredients, const BusinessRules& rules,
                    vector<Order>& orders);
bool readOrderAction(OrderAction& action);
// This completes receipt, history, and order-number persistence for a confirmed sale.
bool saveConfirmedOrder(Order& order, const vector<Ingredient>& ingredients,
                        const BusinessRules& rules,
                        const string& transactionDate = "");
// This runs the customer order selection and confirmation workflow.
void createOrder(const vector<Ingredient>& ingredients, const BusinessRules& rules);
template <typename T>
vector<pair<string, T>> rankUsage(const map<string, T>& usage);
template <typename T>
string lowestUsage(const map<string, T>& usage);
template <typename T>
void writeRankings(ostream& output, const vector<pair<string, T>>& ranked,
                   const string& unit);
bool reportRangeAvailable(int first, int last);
bool initializeReportUsage(const vector<Ingredient>& ingredients, ReportTotals& totals);
bool accumulateSaleTotals(const SaleSummary& sale, ReportTotals& totals);
bool calculateReportFinancials(const BusinessRules& rules, ReportTotals& totals);
bool buildReportTotals(const ReportBatch& batch, const vector<Ingredient>& ingredients,
                       const BusinessRules& rules,
                       const set<string>& previouslyChargedDates, ReportTotals& totals);
void writeReportHeaderAndFinancials(ostream& report, const ReportBatch& batch,
                                    const ReportTotals& totals);
void writeReportPopularity(ostream& report, const ReportTotals& totals);
void writeReportWeightAndHighlights(ostream& report, const BusinessRules& rules,
                                    const ReportTotals& totals);
void writeReportTransactions(ostream& report, const ReportBatch& batch);
void generateManagerReport(const vector<Ingredient>& ingredients, const BusinessRules& rules);
void displayMainMenu();
// This saves yesterday's sample orders, then runs the manager report.
void yesterdaysSales(const vector<Ingredient>& ingredients, const BusinessRules& rules);
// This loads the settings and starts the menu.
int main();

// GENERIC UTILITY FUNCTIONS
string formatMoney(long long cents)
{
    ostringstream output;
    if (cents < 0) { output << '-'; }
    long long whole = cents / 100;
    long long fraction = cents % 100;
    output << '$' << (whole < 0 ? -whole : whole) << '.'
           << setfill('0') << setw(2) << (fraction < 0 ? -fraction : fraction);
    return output.str();
}
bool moneyToCents(double amount, long long& cents)
{
    long double rounded = round(static_cast<long double>(amount) * 100);
    if (!isfinite(amount) || amount < 0 ||
        rounded >= static_cast<long double>(numeric_limits<long long>::max()))
    {
        cerr << "Error: a monetary amount is too large or invalid.\n";
        return false;
    }
    cents = static_cast<long long>(rounded);
    return true;
}
bool addCents(long long value, long long& total)
{
    if (value < 0 || total > numeric_limits<long long>::max() - value)
    {
        cerr << "Error: report totals are too large to calculate.\n";
        return false;
    }
    total += value;
    return true;
}
bool isValidDate(const string& date)
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') { return false; }
    for (size_t i = 0; i < date.size(); ++i)
    {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) { return false; }
    }
    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));
    if (year < 1 || month < 1 || month > 12) { return false; }
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = days[month - 1];
    if (month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) { ++maxDay; }
    return day >= 1 && day <= maxDay;
}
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
bool getYesterdayDate(string& date)
{
    time_t now = time(nullptr);
    if (now == static_cast<time_t>(-1))
    {
        cerr << "Error: could not read the system clock.\n";
        return false;
    }
    const tm* local = localtime(&now);
    if (local == nullptr)
    {
        cerr << "Error: could not determine the local date.\n";
        return false;
    }
    tm yesterday = *local;
    --yesterday.tm_mday;
    yesterday.tm_isdst = -1;
    time_t previousDay = mktime(&yesterday);
    if (previousDay == static_cast<time_t>(-1))
    {
        cerr << "Error: could not determine yesterday's local date.\n";
        return false;
    }
    const tm* previousLocal = localtime(&previousDay);
    char formatted[11];
    if (previousLocal == nullptr ||
        strftime(formatted, sizeof(formatted), "%Y-%m-%d", previousLocal) == 0)
    {
        cerr << "Error: could not format yesterday's local date.\n";
        return false;
    }
    date = formatted;
    return true;
}
double simulateFinalWeight(double expectedWeight)
{
    if (!isfinite(expectedWeight) || expectedWeight < MIN_EXPECTED_WEIGHT_OUNCES)
    {
        throw invalid_argument("Expected weight must be at least 0.99 ounces.");
    }
    double variance = ((rand() % 199) - 99) / 100.0;
    return expectedWeight + variance;
}
bool flavorComponents(const string& name, vector<string>& components)
{
    const string suffix = " Swirl";
    if (name.size() < suffix.size() ||
        name.compare(name.size() - suffix.size(), suffix.size(), suffix) != 0)
    {
        components.push_back(name);
        return !name.empty();
    }
    string pair = name.substr(0, name.size() - suffix.size());
    size_t separator = pair.find(" and ");
    if (separator == string::npos || separator == 0 ||
        separator + 5 == pair.size() || pair.find(" and ", separator + 5) != string::npos)
    {
        return false;
    }
    components.push_back(pair.substr(0, separator));
    components.push_back(pair.substr(separator + 5));
    return components[0] != components[1];
}

// FILE MANAGEMENT FUNCTIONS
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
bool replaceTextFile(const string& filename, const string& contents)
{
    const string temporaryFile = filename + ".tmp";
    if (!writeExclusiveFile(temporaryFile, contents)) { return false; }
    error_code error;
    filesystem::rename(temporaryFile, filename, error);
    if (error)
    {
        cerr << "Error: could not update " << filename << ": "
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
bool incrementOrderNumber(int orderNumber)
{
    const string temporaryFile = "currentOrderNumber.txt.tmp";
    if (!writeExclusiveFile(temporaryFile, to_string(orderNumber + 1) + "\n")) { return false; }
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

// BUSINESS RULE FUNCTIONS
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
        {"ALLOWABLE_WASTE_PERCENT", &rules.allowableWastePercent, false},
        {"STARTING_TOPPING_INVENTORY", &rules.startingToppingInventory, false},
        {"DAILY_LABOR_COST", &rules.dailyLaborCost, false},
        {"DAILY_RENT_ALLOCATION", &rules.dailyRentAllocation, false},
        {"DAILY_UTILITIES_COST", &rules.dailyUtilitiesCost, false},
        {"DAILY_MAINTENANCE_COST", &rules.dailyMaintenanceCost, false}
    };
    // read each line and match to entries
    string line;
    int lineNumber = 0;
    while (getline(input, line))
    {
        ++lineNumber;
        istringstream row(line);
        string name;
        if (!(row >> name)) { continue; }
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
    if (rules.taxRate > 1 || rules.allowableWastePercent > 100 ||
        rules.startingToppingInventory >=
            static_cast<double>(numeric_limits<long long>::max()) ||
        floor(rules.startingToppingInventory) != rules.startingToppingInventory)
    {
        cerr << "Error: TAX_RATE must be at most 1 and "
             << "ALLOWABLE_WASTE_PERCENT must be at most 100; "
             << "STARTING_TOPPING_INVENTORY must be a whole number of ounces.\n";
        return false;
    }
    return true;
}

// INGREDIENT LOADING FUNCTIONS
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
        if (last == string::npos) { continue; }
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

// SALES HISTORY FUNCTIONS
void writeSale(ostream& output, const SaleSummary& sale)
{
    const Order& order = sale.order;
    output << setprecision(numeric_limits<double>::max_digits10)
           << SALES_RECORD_VERSION << ' ' << order.orderNumber << ' ' << quoted(order.date) << ' '
           << quoted(order.cupSize) << ' ' << quoted(order.flavor.name) << ' '
           << order.flavor.productionCost << ' ' << sale.yogurtWeight << ' '
           << order.expectedWeight << ' ' << order.actualWeight << ' '
           << sale.basePrice << ' ' << sale.additionalRate << ' ' << sale.taxRate << ' '
           << sale.subtotalCents << ' ' << sale.totalCents << ' ' << sale.costCents << ' '
           << order.toppings.size();
    for (const ToppingSelection& topping : order.toppings)
    {
        output << ' ' << quoted(topping.topping.name) << ' '
               << topping.topping.productionCost << ' ' << topping.scoops;
    }
    output << '\n';
}
bool loadSalesHistory(vector<SaleSummary>& sales)
{
    ifstream input("salesHistory.txt");
    if (!input)
    {
        cerr << "Error: could not open salesHistory.txt.\n";
        return false;
    }
    vector<SaleSummary> loaded;
    string line;
    int lineNumber = 0;
    int previous = 0;
    while (getline(input, line))
    {
        ++lineNumber;
        istringstream row(line);
        SaleSummary sale{};
        Order& order = sale.order;
        string version;
        size_t toppingCount;
        if (!(row >> version >> order.orderNumber >> quoted(order.date)
                  >> quoted(order.cupSize) >> quoted(order.flavor.name)
                  >> order.flavor.productionCost >> sale.yogurtWeight
                  >> order.expectedWeight >> order.actualWeight >> sale.basePrice
                  >> sale.additionalRate >> sale.taxRate >> sale.subtotalCents
                  >> sale.totalCents >> sale.costCents >> toppingCount) ||
            version != SALES_RECORD_VERSION || order.orderNumber <= previous || !isValidDate(order.date) ||
            (order.cupSize != "Small" && order.cupSize != "Medium" && order.cupSize != "Large") ||
            order.flavor.name.empty() || !isfinite(order.flavor.productionCost) ||
            order.flavor.productionCost < 0 || !isfinite(sale.yogurtWeight) ||
            sale.yogurtWeight < 0 || !isfinite(order.expectedWeight) ||
            order.expectedWeight < MIN_EXPECTED_WEIGHT_OUNCES || !isfinite(order.actualWeight) ||
            order.actualWeight < 0 || !isfinite(sale.basePrice) || sale.basePrice < 0 ||
            !isfinite(sale.additionalRate) || sale.additionalRate < 0 ||
            !isfinite(sale.taxRate) || sale.taxRate < 0 || sale.taxRate > 1 ||
            sale.subtotalCents < 0 || sale.totalCents < 0 || sale.costCents < 0)
        {
            cerr << "Error: invalid salesHistory.txt record on line " << lineNumber << ".\n";
            return false;
        }
        order.flavor.type = "Yogurt Flavor";
        vector<string> components;
        if (!flavorComponents(order.flavor.name, components))
        {
            cerr << "Error: invalid flavor on salesHistory.txt line " << lineNumber << ".\n";
            return false;
        }
        double expected = sale.yogurtWeight;
        for (size_t i = 0; i < toppingCount; ++i)
        {
            ToppingSelection topping{};
            if (!(row >> quoted(topping.topping.name) >> topping.topping.productionCost
                      >> topping.scoops) ||
                topping.topping.name.empty() || !isfinite(topping.topping.productionCost) ||
                topping.topping.productionCost < 0 || topping.scoops < 1)
            {
                cerr << "Error: invalid topping on salesHistory.txt line " << lineNumber << ".\n";
                return false;
            }
            for (const ToppingSelection& existing : order.toppings)
            {
                if (existing.topping.name == topping.topping.name)
                {
                    cerr << "Error: duplicate topping on salesHistory.txt line " << lineNumber << ".\n";
                    return false;
                }
            }
            topping.topping.type = "Topping";
            expected += topping.scoops;
            order.toppings.push_back(topping);
        }
        string extra;
        if ((row >> extra) || !isfinite(expected) ||
            fabs(expected - order.expectedWeight) > 1e-8 * max(1.0, order.expectedWeight))
        {
            cerr << "Error: invalid data on salesHistory.txt line " << lineNumber << ".\n";
            return false;
        }
        previous = order.orderNumber;
        loaded.push_back(sale);
    }
    if (input.bad())
    {
        cerr << "Error: could not read salesHistory.txt.\n";
        return false;
    }
    sales = loaded;
    return true;
}
bool loadLastReportedOrderNumber(int& lastReportedOrderNumber)
{
    error_code error;
    bool exists = filesystem::exists("lastReportedOrderNumber.txt", error);
    if (error)
    {
        cerr << "Error: could not inspect report checkpoint: " << error.message() << ".\n";
        return false;
    }
    if (!exists)
    {
        lastReportedOrderNumber = 0;
        return true;
    }
    ifstream input("lastReportedOrderNumber.txt");
    string extra;
    if (!(input >> lastReportedOrderNumber) || (input >> extra) || input.bad() ||
        lastReportedOrderNumber < 0)
    {
        cerr << "Error: invalid lastReportedOrderNumber.txt.\n";
        return false;
    }
    return true;
}
bool saveLastReportedOrderNumber(int lastReportedOrderNumber)
{
    return replaceTextFile("lastReportedOrderNumber.txt",
                           to_string(lastReportedOrderNumber) + "\n");
}
bool validateCheckpoint(int checkpoint, const vector<SaleSummary>& sales)
{
    if (checkpoint == 0) { return true; }
    for (const SaleSummary& sale : sales)
    {
        if (sale.order.orderNumber == checkpoint) { return true; }
    }
    cerr << "Error: report checkpoint does not match an order in salesHistory.txt.\n";
    return false;
}
bool checkSaleNumber(int orderNumber, const vector<SaleSummary>& sales)
{
    int checkpoint;
    if (!loadLastReportedOrderNumber(checkpoint) || !validateCheckpoint(checkpoint, sales)) { return false; }
    if ((!sales.empty() && orderNumber <= sales.back().order.orderNumber) ||
        orderNumber <= checkpoint)
    {
        cerr << "Error: next order number conflicts with sales history or report checkpoint.\n";
        return false;
    }
    return true;
}
bool saveTransaction(const SaleSummary& sale, const BusinessRules& rules)
{
    vector<SaleSummary> sales;
    if (!loadSalesHistory(sales) || !checkSaleNumber(sale.order.orderNumber, sales) ||
        !checkToppingInventory(sale.order, sales, rules))
    {
        return false;
    }
    ostringstream contents;
    for (const SaleSummary& existing : sales) { writeSale(contents, existing); }
    writeSale(contents, sale);
    return replaceTextFile("salesHistory.txt", contents.str());
}

// INVENTORY FUNCTIONS
bool getStartingToppingOunces(const BusinessRules& rules, long long& ounces)
{
    if (!isfinite(rules.startingToppingInventory) ||
        rules.startingToppingInventory < 0 ||
        rules.startingToppingInventory >=
            static_cast<double>(numeric_limits<long long>::max()) ||
        floor(rules.startingToppingInventory) != rules.startingToppingInventory)
    {
        cerr << "Error: STARTING_TOPPING_INVENTORY must be a nonnegative whole "
             << "number of ounces.\n";
        return false;
    }
    ounces = static_cast<long long>(rules.startingToppingInventory);
    return true;
}
bool calculateToppingInventory(const vector<SaleSummary>& sales,
                               const BusinessRules& rules,
                               map<string, long long>& inventory)
{
    long long startingOunces;
    if (!getStartingToppingOunces(rules, startingOunces)) { return false; }
    map<string, long long> remaining;
    for (const SaleSummary& sale : sales)
    {
        for (const ToppingSelection& selection : sale.order.toppings)
        {
            if (selection.scoops < 1)
            {
                cerr << "Error: invalid topping quantity in sales history.\n";
                return false;
            }
            auto entry = remaining.emplace(selection.topping.name, startingOunces);
            long long& stock = entry.first->second;
            if (stock < numeric_limits<long long>::min() + selection.scoops)
            {
                cerr << "Error: topping inventory is too large to calculate.\n";
                return false;
            }
            stock -= selection.scoops;
        }
    }
    inventory = remaining;
    return true;
}
long long toppingStock(const string& name, const map<string, long long>& inventory,
                       const BusinessRules& rules)
{
    auto entry = inventory.find(name);
    return entry == inventory.end()
               ? static_cast<long long>(rules.startingToppingInventory)
               : entry->second;
}
bool availableForOrder(const string& name, const Order& order,
                       const map<string, long long>& inventory,
                       const BusinessRules& rules, long long& available)
{
    available = toppingStock(name, inventory, rules);
    for (const ToppingSelection& selection : order.toppings)
    {
        if (selection.topping.name == name)
        {
            if (selection.scoops < 1 ||
                available < numeric_limits<long long>::min() + selection.scoops)
            {
                cerr << "Error: invalid topping quantity in the current order.\n";
                return false;
            }
            available -= selection.scoops;
        }
    }
    return true;
}
bool checkToppingInventory(const Order& order, const vector<SaleSummary>& sales,
                           const BusinessRules& rules)
{
    map<string, long long> inventory;
    if (!calculateToppingInventory(sales, rules, inventory)) { return false; }
    map<string, long long> requested;
    for (const ToppingSelection& selection : order.toppings)
    {
        long long& scoops = requested[selection.topping.name];
        if (selection.scoops < 1 ||
            scoops > numeric_limits<long long>::max() - selection.scoops)
        {
            cerr << "Error: invalid topping quantity in the order.\n";
            return false;
        }
        scoops += selection.scoops;
    }
    for (const auto& selection : requested)
    {
        long long stock = toppingStock(selection.first, inventory, rules);
        if (selection.second > stock)
        {
            cerr << "Error: insufficient " << selection.first << " inventory ("
                 << stock << " oz remaining; " << selection.second << " oz requested).\n";
            return false;
        }
    }
    return true;
}

// ORDER CALCULATION FUNCTIONS
void getCupValues(const Order& order, const BusinessRules& rules,
                  double& basePrice, double& includedWeight)
{
    if (order.cupSize == "Small")
    {
        basePrice = rules.smallPrice;
        includedWeight = rules.smallIncludedWeight;
    }     else if (order.cupSize == "Medium")
    {
        basePrice = rules.mediumPrice;
        includedWeight = rules.mediumIncludedWeight;
    }     else if (order.cupSize == "Large")
    {
        basePrice = rules.largePrice;
        includedWeight = rules.largeIncludedWeight;
    }     else { throw invalid_argument("Unknown cup size."); }
}
double calculateOrderSubtotal(const Order& order, const BusinessRules& rules)
{
    double basePrice;
    double includedWeight;
    getCupValues(order, rules, basePrice, includedWeight);
    if (!isfinite(order.actualWeight) || order.actualWeight < 0)
    {
        throw invalid_argument("Actual weight must be nonnegative and finite.");
    }
    double extraWeight = order.actualWeight > includedWeight
                             ? order.actualWeight - includedWeight
                             : 0;
    double subtotal = basePrice + extraWeight * rules.additionalOunceRate;
    if (!isfinite(subtotal)) { throw overflow_error("Order subtotal is too large to calculate."); }
    return subtotal;
}
double calculateOrderTotal(const Order& order, const BusinessRules& rules)
{
    double total = calculateOrderSubtotal(order, rules) * (1 + rules.taxRate);
    if (!isfinite(total)) { throw overflow_error("Order total is too large to calculate."); }
    return total;
}
bool prepareSale(const Order& order, const BusinessRules& rules,
                 const vector<Ingredient>& ingredients, SaleSummary& sale)
{
    vector<string> components;
    if (!flavorComponents(order.flavor.name, components))
    {
        cerr << "Error: invalid swirl flavor " << order.flavor.name << ".\n";
        return false;
    }
    for (const string& component : components)
    {
        bool found = false;
        for (const Ingredient& ingredient : ingredients)
        {
            if (ingredient.type == "Yogurt Flavor" && ingredient.name == component)
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            cerr << "Error: swirl component " << component
                 << " is missing from ingredients.txt.\n";
            return false;
        }
    }
    sale = SaleSummary{};
    sale.order = order;
    getCupValues(order, rules, sale.basePrice, sale.yogurtWeight);
    sale.additionalRate = rules.additionalOunceRate;
    sale.taxRate = rules.taxRate;
    double cost = sale.yogurtWeight * order.flavor.productionCost;
    for (const ToppingSelection& selection : order.toppings)
    {
        cost += selection.scoops * selection.topping.productionCost;
    }
    return moneyToCents(calculateOrderSubtotal(order, rules), sale.subtotalCents) &&
           moneyToCents(calculateOrderTotal(order, rules), sale.totalCents) &&
           moneyToCents(cost, sale.costCents);
}

// RECEIPT FUNCTIONS
bool generateReceipt(const Order& order, long long totalCents)
{
    ostringstream receipt;
    receipt << "MAC'S FROZEN YOGURT\n"
            << "Order number: " << order.orderNumber
            << "\nDate: " << order.date
            << "\nCup size: " << order.cupSize
            << "\nFlavor: " << order.flavor.name
            << "\nToppings:";
    if (order.toppings.empty()) { receipt << " none\n"; }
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
            << "Customer total: " << formatMoney(totalCents) << '\n';
    return writeExclusiveFile("customer-receipt-" + to_string(order.orderNumber) + ".txt",
                              receipt.str());
}

// ORDER WORKFLOW FUNCTIONS
void displayOrderSummary(const Order& order)
{
    cout << "\nCURRENT ORDER\n"
         << "Size: " << (order.cupSize.empty() ? "(not selected)" : order.cupSize)
         << "\nFlavor: " << (order.flavor.name.empty() ? "(not selected)" : order.flavor.name)
         << "\nToppings:";
    if (order.toppings.empty()) { cout << " none\n"; }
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
    if (!(input >> choice) || (input >> extra)) { choice = -1; }
    return true;
}
bool selectCupSize(Order& order, const BusinessRules& rules)
{
    while (order.cupSize.empty())
    {
        displayOrderSummary(order);
        cout << "Choose a cup size: 1. Small  2. Medium  3. Large\nChoice: ";
        int choice;
        if (!readOrderChoice(choice)) { return false; }
        if (choice == 1)
        {
            order.cupSize = "Small";
            order.expectedWeight = rules.smallIncludedWeight;
        }         else if (choice == 2)
        {
            order.cupSize = "Medium";
            order.expectedWeight = rules.mediumIncludedWeight;
        }         else if (choice == 3)
        {
            order.cupSize = "Large";
            order.expectedWeight = rules.largeIncludedWeight;
        }         else { cout << "Please choose 1, 2, or 3.\n"; }
    }
    return true;
}
bool selectFlavor(Order& order, const vector<const Ingredient*>& flavors)
{
    while (order.flavor.name.empty())
    {
        displayOrderSummary(order);
        cout << "Choose a yogurt flavor:\n";
        for (size_t i = 0; i < flavors.size(); ++i) { cout << i + 1 << ". " << flavors[i]->name << '\n'; }
        cout << "Choice: ";
        int choice;
        if (!readOrderChoice(choice)) { return false; }
        if (choice < 1 || static_cast<size_t>(choice) > flavors.size())
        {
            cout << "Please choose a listed flavor.\n";
            continue;
        }
        order.flavor = *flavors[choice - 1];
    }
    return true;
}
bool selectToppings(Order& order, const vector<const Ingredient*>& toppings,
                    const map<string, long long>& inventory,
                    const BusinessRules& rules)
{
    while (true)
    {
        displayOrderSummary(order);
        cout << "Choose a topping, or 0 to finish toppings:\n";
        for (size_t i = 0; i < toppings.size(); ++i)
        {
            long long available;
            if (!availableForOrder(toppings[i]->name, order, inventory, rules, available)) { return false; }
            cout << i + 1 << ". " << toppings[i]->name << " (" << available
                 << " oz remaining";
            if (available < 0) { cout << "; previous sales exceed starting stock"; }
            cout << ")\n";
        }
        cout << "Choice: ";
        int choice;
        if (!readOrderChoice(choice)) { return false; }
        if (choice == 0) { return true; }
        if (choice < 1 || static_cast<size_t>(choice) > toppings.size())
        {
            cout << "Please choose a listed topping or 0.\n";
            continue;
        }
        const Ingredient& topping = *toppings[choice - 1];
        long long available;
        if (!availableForOrder(topping.name, order, inventory, rules, available)) { return false; }
        if (available <= 0)
        {
            cout << topping.name << " is out of stock.\n";
            continue;
        }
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
            cout << "How many 1 oz scoops of " << topping.name
                 << "? (" << available << " oz available; 0 to choose another): ";
            int scoops;
            if (!readOrderChoice(scoops)) { return false; }
            if (scoops == 0) { break; }
            if (scoops < 1 ||
                (existing != nullptr && scoops > numeric_limits<int>::max() - existing->scoops) ||
                !isfinite(order.expectedWeight + scoops))
            {
                cout << "Please enter a valid positive scoop count.\n";
                continue;
            }
            if (scoops > available)
            {
                cout << "Only " << available << " oz of " << topping.name
                     << " is available for this order.\n";
                continue;
            }
            if (existing != nullptr) { existing->scoops += scoops; }
            else
            {
                order.toppings.push_back({topping, scoops});
            }
            order.expectedWeight += scoops;
            break;
        }
    }
}
bool loadTestOrders(const vector<Ingredient>& ingredients, const BusinessRules& rules,
                    vector<Order>& orders)
{
    ifstream input("testOrders.txt");
    if (!input)
    {
        cerr << "Error: could not open testOrders.txt.\n";
        return false;
    }
    auto trim = [](const string& value)
    {
        size_t first = value.find_first_not_of(" \t\r\n");
        if (first == string::npos) { return string(); }
        size_t last = value.find_last_not_of(" \t\r\n");
        return value.substr(first, last - first + 1);
    };
    vector<Order> loaded;
    string line;
    int lineNumber = 0;
    while (getline(input, line))
    {
        ++lineNumber;
        string record = trim(line);
        if (record.empty() || record[0] == '#') { continue; }
        size_t firstSeparator = record.find('|');
        size_t secondSeparator = firstSeparator == string::npos
                                     ? string::npos
                                     : record.find('|', firstSeparator + 1);
        if (firstSeparator == string::npos || secondSeparator == string::npos ||
            record.find('|', secondSeparator + 1) != string::npos)
        {
            cerr << "Error: invalid test order on line " << lineNumber
                 << "; expected cup size|flavor|topping:scoops.\n";
            return false;
        }
        Order order{};
        order.cupSize = trim(record.substr(0, firstSeparator));
        string flavorName = trim(record.substr(firstSeparator + 1,
                                                secondSeparator - firstSeparator - 1));
        string toppingData = trim(record.substr(secondSeparator + 1));
        if (order.cupSize != "Small" && order.cupSize != "Medium" &&
            order.cupSize != "Large")
        {
            cerr << "Error: invalid cup size on testOrders.txt line "
                 << lineNumber << ".\n";
            return false;
        }
        bool flavorFound = false;
        for (const Ingredient& ingredient : ingredients)
        {
            if (ingredient.type == "Yogurt Flavor" && ingredient.name == flavorName)
            {
                order.flavor = ingredient;
                flavorFound = true;
                break;
            }
        }
        vector<string> components;
        if (!flavorFound || !flavorComponents(flavorName, components))
        {
            cerr << "Error: unknown or invalid flavor on testOrders.txt line "
                 << lineNumber << ".\n";
            return false;
        }
        for (const string& component : components)
        {
            bool componentFound = false;
            for (const Ingredient& ingredient : ingredients)
            {
                if (ingredient.type == "Yogurt Flavor" && ingredient.name == component)
                {
                    componentFound = true;
                    break;
                }
            }
            if (!componentFound)
            {
                cerr << "Error: missing swirl component " << component
                     << " on testOrders.txt line " << lineNumber << ".\n";
                return false;
            }
        }
        double basePrice;
        getCupValues(order, rules, basePrice, order.expectedWeight);
        size_t selectionStart = 0;
        while (!toppingData.empty() && selectionStart < toppingData.size())
        {
            size_t selectionEnd = toppingData.find(';', selectionStart);
            string selection = trim(toppingData.substr(
                selectionStart, selectionEnd == string::npos
                                    ? string::npos
                                    : selectionEnd - selectionStart));
            size_t colon = selection.find(':');
            if (selection.empty() || colon == string::npos ||
                selection.find(':', colon + 1) != string::npos)
            {
                cerr << "Error: invalid topping selection on testOrders.txt line "
                     << lineNumber << ".\n";
                return false;
            }
            string toppingName = trim(selection.substr(0, colon));
            string scoopText = trim(selection.substr(colon + 1));
            istringstream scoopInput(scoopText);
            int scoops;
            string extra;
            if (toppingName.empty() || !(scoopInput >> scoops) ||
                (scoopInput >> extra) || scoops < 1)
            {
                cerr << "Error: invalid scoop count on testOrders.txt line "
                     << lineNumber << ".\n";
                return false;
            }
            const Ingredient* topping = nullptr;
            for (const Ingredient& ingredient : ingredients)
            {
                if (ingredient.type == "Topping" && ingredient.name == toppingName)
                {
                    topping = &ingredient;
                    break;
                }
            }
            if (topping == nullptr)
            {
                cerr << "Error: unknown topping " << toppingName
                     << " on testOrders.txt line " << lineNumber << ".\n";
                return false;
            }
            ToppingSelection* existing = nullptr;
            for (ToppingSelection& current : order.toppings)
            {
                if (current.topping.name == toppingName)
                {
                    existing = &current;
                    break;
                }
            }
            if ((existing != nullptr &&
                 scoops > numeric_limits<int>::max() - existing->scoops) ||
                !isfinite(order.expectedWeight + scoops))
            {
                cerr << "Error: test order quantities are too large on line "
                     << lineNumber << ".\n";
                return false;
            }
            if (existing != nullptr) { existing->scoops += scoops; }
            else
            {
                order.toppings.push_back({*topping, scoops});
            }
            order.expectedWeight += scoops;
            if (selectionEnd == string::npos) { break; }
            selectionStart = selectionEnd + 1;
            if (selectionStart == toppingData.size())
            {
                cerr << "Error: empty topping selection on testOrders.txt line "
                     << lineNumber << ".\n";
                return false;
            }
        }
        if (order.expectedWeight < MIN_EXPECTED_WEIGHT_OUNCES)
        {
            cerr << "Error: expected weight is too small on testOrders.txt line "
                 << lineNumber << ".\n";
            return false;
        }
        loaded.push_back(order);
    }
    if (input.bad())
    {
        cerr << "Error: could not read testOrders.txt.\n";
        return false;
    }
    if (loaded.empty())
    {
        cerr << "Error: testOrders.txt contains no order records.\n";
        return false;
    }
    orders = loaded;
    return true;
}
bool readOrderAction(OrderAction& action)
{
    while (true)
    {
        int choice;
        if (!readOrderChoice(choice)) { return false; }
        if (choice == 1) action = OrderAction::Confirm;
        else if (choice == 2) action = OrderAction::Restart;
        else if (choice == 3) action = OrderAction::Cancel;
        else if (choice == 4) action = OrderAction::ChangeToppings;
        else
        {
            cout << "Please choose 1, 2, 3, or 4.\n";
            continue;
        }
        return true;
    }
}
bool saveConfirmedOrder(Order& order, const vector<Ingredient>& ingredients,
                        const BusinessRules& rules, const string& transactionDate)
{
    if (order.expectedWeight < MIN_EXPECTED_WEIGHT_OUNCES)
    {
        cerr << "Error: expected weight must be at least 0.99 oz.\n";
        return false;
    }
    if (transactionDate.empty())
    {
        if (!getLocalDate(order.date)) { return false; }
    }     else
    {
        if (!isValidDate(transactionDate))
        {
            cerr << "Error: invalid transaction date.\n";
            return false;
        }
        order.date = transactionDate;
    }
    if (!loadNextOrderNumber(order.orderNumber)) { return false; }
    order.actualWeight = simulateFinalWeight(order.expectedWeight);
    try
    {
        SaleSummary sale;
        vector<SaleSummary> sales;
        if (!prepareSale(order, rules, ingredients, sale) ||
            !loadSalesHistory(sales) || !checkSaleNumber(order.orderNumber, sales) ||
            !checkToppingInventory(order, sales, rules))
        {
            return false;
        }
        if (!generateReceipt(order, sale.totalCents)) { return false; }
        string receiptName = "customer-receipt-" + to_string(order.orderNumber) + ".txt";
        if (!saveTransaction(sale, rules))
        {
            cerr << "Error: " << receiptName
                 << " was saved, but the transaction was not recorded. "
                 << "Resolve this before processing another order.\n";
            return false;
        }
        if (!incrementOrderNumber(order.orderNumber))
        {
            cerr << "Error: " << receiptName
                 << " and its transaction were saved, but the next order number "
                 << "was not updated. Resolve this before processing another order.\n";
            return false;
        }
        cout << fixed << setprecision(2)
             << "\nORDER CONFIRMED\nOrder number: " << order.orderNumber
             << "\nDate: " << order.date
             << "\nFinal weight: " << order.actualWeight << " oz"
             << "\nCustomer total: " << formatMoney(sale.totalCents)
             << "\nReceipt saved: customer-receipt-" << order.orderNumber << ".txt\n";
    }
    catch (const overflow_error& error)
    {
        cerr << "Error: " << error.what() << '\n';
        return false;
    }
    return true;
}
void createOrder(const vector<Ingredient>& ingredients, const BusinessRules& rules)
{
    vector<const Ingredient*> flavors;
    vector<const Ingredient*> toppings;
    for (const Ingredient& ingredient : ingredients)
    {
        if (ingredient.type == "Yogurt Flavor") flavors.push_back(&ingredient);
        else if (ingredient.type == "Topping") toppings.push_back(&ingredient);
    }
    if (flavors.empty())
    {
        cerr << "Error: at least one yogurt flavor is needed to create an order.\n";
        return;
    }
    vector<SaleSummary> previousSales;
    map<string, long long> inventory;
    if (!loadSalesHistory(previousSales) ||
        !calculateToppingInventory(previousSales, rules, inventory))
    {
        return;
    }
    while (true)
    {
        Order order{};
        if (!selectCupSize(order, rules) || !selectFlavor(order, flavors)) return;
        while (true)
        {
            if (!selectToppings(order, toppings, inventory, rules)) return;
            displayOrderSummary(order);
            cout << "1. Confirm order  2. Restart  3. Cancel  4. Change toppings\nChoice: ";
            OrderAction action;
            if (!readOrderAction(action)) return;
            if (action == OrderAction::Restart)
            {
                cout << "Starting the order over.\n";
                break;
            }
            if (action == OrderAction::Cancel)
            {
                cout << "Order canceled; no sale was saved.\n";
                return;
            }
            if (action == OrderAction::ChangeToppings)
            {
                order.toppings.clear();
                double basePrice;
                getCupValues(order, rules, basePrice, order.expectedWeight);
                cout << "Toppings cleared; select them again.\n";
                continue;
            }
            saveConfirmedOrder(order, ingredients, rules);
            return;
        }
    }
}

// REPORTING HELPER FUNCTIONS
template <typename T>
vector<pair<string, T>> rankUsage(const map<string, T>& usage)
{
    vector<pair<string, T>> ranked(usage.begin(), usage.end());
    sort(ranked.begin(), ranked.end(), [](const pair<string, T>& a,
                                          const pair<string, T>& b)
    {
        return a.second != b.second ? a.second > b.second : a.first < b.first;
    });
    return ranked;
}
template <typename T>
string lowestUsage(const map<string, T>& usage)
{
    if (usage.empty()) { return "None"; }
    auto lowest = min_element(usage.begin(), usage.end(),
                              [](const pair<string, T>& a, const pair<string, T>& b)
    {
        return a.second != b.second ? a.second < b.second : a.first < b.first;
    });
    return lowest->first;
}
template <typename T>
void writeRankings(ostream& output, const vector<pair<string, T>>& ranked,
                   const string& unit)
{
    int displayed = 0;
    for (const auto& entry : ranked)
    {
        if (entry.second > 0 && displayed < 3)
        {
            output << ++displayed << ". " << entry.first << " - "
                   << entry.second << unit << '\n';
        }
    }
    if (displayed == 0) { output << "None\n"; }
}
bool reportRangeAvailable(int first, int last)
{
    error_code error;
    filesystem::directory_iterator entry(".", error);
    filesystem::directory_iterator end;
    if (error)
    {
        cerr << "Error: could not inspect existing reports: " << error.message() << ".\n";
        return false;
    }
    for (; entry != end; entry.increment(error))
    {
        if (error)
        {
            cerr << "Error: could not inspect existing reports: " << error.message() << ".\n";
            return false;
        }
        string name = entry->path().filename().string();
        const string prefix = "ManagerReport_";
        const string suffix = ".txt";
        if (name.size() <= prefix.size() + suffix.size() ||
            name.compare(0, prefix.size(), prefix) != 0 ||
            name.compare(name.size() - suffix.size(), suffix.size(), suffix) != 0)
        {
            continue;
        }
        istringstream range(name.substr(prefix.size(),
                                        name.size() - prefix.size() - suffix.size()));
        int existingFirst;
        int existingLast;
        char separator;
        string extra;
        if ((range >> existingFirst >> separator >> existingLast) && separator == '_' &&
            !(range >> extra) && existingFirst > 0 && existingLast >= existingFirst &&
            existingFirst <= last && first <= existingLast)
        {
            cerr << "Error: existing report " << name
                 << " overlaps this batch; resolve the report checkpoint before retrying.\n";
            return false;
        }
    }
    if (error)
    {
        cerr << "Error: could not inspect existing reports: " << error.message() << ".\n";
        return false;
    }
    return true;
}
bool initializeReportUsage(const vector<Ingredient>& ingredients, ReportTotals& totals)
{
    totals.cupSizes = { {"Small", 0}, {"Medium", 0}, {"Large", 0} };
    for (const Ingredient& ingredient : ingredients)
    {
        if (ingredient.type == "Topping") { totals.toppings[ingredient.name] = 0; }
        else if (ingredient.type == "Yogurt Flavor")
        {
            vector<string> components;
            if (!flavorComponents(ingredient.name, components))
            {
                cerr << "Error: invalid swirl flavor " << ingredient.name << ".\n";
                return false;
            }
            for (const string& component : components) { totals.flavors[component] = 0; }
        }
    }
    return true;
}
bool accumulateSaleTotals(const SaleSummary& sale, ReportTotals& totals)
{
    if (!addCents(sale.subtotalCents, totals.revenueCents) ||
        !addCents(sale.costCents, totals.productionCostCents))
    {
        return false;
    }
    ++totals.cupSizes[sale.order.cupSize];
    totals.expectedWeight += sale.order.expectedWeight;
    totals.actualWeight += sale.order.actualWeight;
    vector<string> components;
    if (!flavorComponents(sale.order.flavor.name, components))
    {
        cerr << "Error: invalid flavor in sales history.\n";
        return false;
    }
    for (const string& component : components)
    {
        totals.flavors[component] += sale.yogurtWeight / components.size();
        if (!isfinite(totals.flavors[component]))
        {
            cerr << "Error: flavor usage is too large to calculate.\n";
            return false;
        }
    }
    for (const ToppingSelection& selection : sale.order.toppings)
    {
        long long& total = totals.toppings[selection.topping.name];
        if (total > numeric_limits<long long>::max() - selection.scoops)
        {
            cerr << "Error: topping usage is too large to calculate.\n";
            return false;
        }
        total += selection.scoops;
    }
    return true;
}
bool calculateReportFinancials(const BusinessRules& rules, ReportTotals& totals)
{
    if (!isfinite(totals.expectedWeight) || !isfinite(totals.actualWeight) ||
        totals.expectedWeight <= 0)
    {
        cerr << "Error: invalid report weight totals.\n";
        return false;
    }
    totals.weightVariance = totals.actualWeight - totals.expectedWeight;
    totals.variancePercent = (totals.weightVariance / totals.expectedWeight) * 100;
    if (!isfinite(totals.variancePercent))
    {
        cerr << "Error: weight variance is too large to calculate.\n";
        return false;
    }
    if (!moneyToCents(rules.dailyLaborCost, totals.laborCents) ||
        !moneyToCents(rules.dailyRentAllocation, totals.rentCents) ||
        !moneyToCents(rules.dailyUtilitiesCost, totals.utilitiesCents) ||
        !moneyToCents(rules.dailyMaintenanceCost, totals.maintenanceCents))
    {
        return false;
    }
    if (!addCents(totals.laborCents, totals.dailyOverheadCents) ||
        !addCents(totals.rentCents, totals.dailyOverheadCents) ||
        !addCents(totals.utilitiesCents, totals.dailyOverheadCents) ||
        !addCents(totals.maintenanceCents, totals.dailyOverheadCents))
    {
        return false;
    }
    for (size_t i = 0; i < totals.newSalesDates.size(); ++i)
    {
        if (!addCents(totals.laborCents, totals.overheadCents) ||
            !addCents(totals.rentCents, totals.overheadCents) ||
            !addCents(totals.utilitiesCents, totals.overheadCents) ||
            !addCents(totals.maintenanceCents, totals.overheadCents))
        {
            return false;
        }
    }
    totals.grossProfitCents = totals.revenueCents - totals.productionCostCents;
    if (totals.grossProfitCents < numeric_limits<long long>::min() + totals.overheadCents)
    {
        cerr << "Error: net profit is too large to calculate.\n";
        return false;
    }
    totals.netProfitCents = totals.grossProfitCents - totals.overheadCents;
    totals.rankedCupSizes = rankUsage(totals.cupSizes);
    totals.rankedFlavors = rankUsage(totals.flavors);
    totals.rankedToppings = rankUsage(totals.toppings);
    totals.leastPopularFlavor = lowestUsage(totals.flavors);
    totals.leastPopularTopping = lowestUsage(totals.toppings);
    return true;
}
bool buildReportTotals(const ReportBatch& batch, const vector<Ingredient>& ingredients,
                       const BusinessRules& rules,
                       const set<string>& previouslyChargedDates, ReportTotals& totals)
{
    if (!initializeReportUsage(ingredients, totals)) { return false; }
    for (const SaleSummary& sale : batch.sales)
    {
        if (previouslyChargedDates.count(sale.order.date) == 0) { totals.newSalesDates.insert(sale.order.date); }
        if (!accumulateSaleTotals(sale, totals)) { return false; }
    }
    return calculateReportFinancials(rules, totals);
}
void writeReportHeaderAndFinancials(ostream& report, const ReportBatch& batch,
                                    const ReportTotals& totals)
{
    const int first = batch.sales.front().order.orderNumber;
    const int last = batch.sales.back().order.orderNumber;
    report << "=======================================\n"
           << "MAC'S FROZEN YOGURT\nEND OF DAY MANAGEMENT REPORT\n"
           << "=======================================\n"
           << "Report Date: " << batch.reportDate
           << "\nOrders Included: " << first << " - " << last
           << "\nNumber Of Orders: " << batch.sales.size()
           << "\nIncluded Order Numbers:";
    for (const SaleSummary& sale : batch.sales) { report << ' ' << sale.order.orderNumber; }
    report << "\nFirst Receipt: customer-receipt-" << first << ".txt"
           << "\nLast Receipt: customer-receipt-" << last << ".txt\n"
           << "\nFINANCIAL SUMMARY (pretax)\n"
           << "Revenue: " << formatMoney(totals.revenueCents)
           << "\nProduction Cost: " << formatMoney(totals.productionCostCents)
           << "\nGross Profit: " << formatMoney(totals.grossProfitCents)
           << "\nNew Sales Dates Charged: " << totals.newSalesDates.size();
    for (const string& date : totals.newSalesDates) { report << ' ' << date; }
    report << "\nLabor (" << formatMoney(totals.laborCents) << " per day): "
           << formatMoney(totals.laborCents * static_cast<long long>(totals.newSalesDates.size()))
           << "\nRent (" << formatMoney(totals.rentCents) << " per day): "
           << formatMoney(totals.rentCents * static_cast<long long>(totals.newSalesDates.size()))
           << "\nUtilities (" << formatMoney(totals.utilitiesCents) << " per day): "
           << formatMoney(totals.utilitiesCents * static_cast<long long>(totals.newSalesDates.size()))
           << "\nMaintenance (" << formatMoney(totals.maintenanceCents) << " per day): "
           << formatMoney(totals.maintenanceCents * static_cast<long long>(totals.newSalesDates.size()))
           << "\nDaily Overhead (per day): " << formatMoney(totals.dailyOverheadCents)
           << "\nOverhead Applied: " << formatMoney(totals.overheadCents)
           << "\nNet Profit: " << formatMoney(totals.netProfitCents) << '\n';
}
void writeReportPopularity(ostream& report, const ReportTotals& totals)
{
    report << "\nCUP SIZE POPULARITY\n";
    for (const auto& entry : totals.rankedCupSizes) { report << entry.first << ": " << entry.second << '\n'; }
    report << "Most Popular Size: " << totals.rankedCupSizes.front().first << '\n';
    report << "\nFLAVOR USAGE (oz)\n";
    for (const auto& entry : totals.rankedFlavors) { report << entry.first << ": " << entry.second << '\n'; }
    report << "TOP FLAVORS\n";
    writeRankings(report, totals.rankedFlavors, " oz");
    report << "LOWEST DEMAND FLAVOR: " << totals.leastPopularFlavor;
    if (!totals.flavors.empty()) { report << " - " << totals.flavors.at(totals.leastPopularFlavor) << " oz"; }
    report << "\nMonitor low-demand flavors across multiple reports before making menu changes.\n"
           << "\nTOPPING USAGE (1 oz scoops)\n";
    for (const auto& entry : totals.rankedToppings) { report << entry.first << ": " << entry.second << '\n'; }
    report << "TOP TOPPINGS\n";
    writeRankings(report, totals.rankedToppings, " scoops");
    report << "LOWEST DEMAND TOPPING: " << totals.leastPopularTopping;
    if (!totals.toppings.empty())
    {
        report << " - " << totals.toppings.at(totals.leastPopularTopping) << " scoops";
    }
    report << "\nCompare low-demand toppings across reports before changing the menu.\n"
           << "\nTOPPING PROFITABILITY\n"
           << "Unavailable: toppings do not have separate selling prices.\n";
}
void writeReportWeightAndHighlights(ostream& report, const BusinessRules& rules,
                                    const ReportTotals& totals)
{
    report << "\nWEIGHT CONTROL\nExpected Product Weight: " << totals.expectedWeight
           << " oz\nActual Product Weight: " << totals.actualWeight
           << " oz\nVariance: " << totals.weightVariance
           << " oz\nWaste Percentage (weight variance): " << totals.variancePercent
           << "%\nThreshold: " << rules.allowableWastePercent << "%\nStatus: "
           << (totals.variancePercent > rules.allowableWastePercent
                   ? "EXCESSIVE VARIANCE - MANAGEMENT REVIEW RECOMMENDED"
                   : totals.variancePercent < 0 ? "BELOW EXPECTED WEIGHT" : "WITHIN ACCEPTABLE RANGE")
           << "\nWeight variance is not a measurement of actual discarded food.\n"
           << "\nDAILY HIGHLIGHTS\nMost Popular Flavor: "
           << (totals.rankedFlavors.empty() || totals.rankedFlavors.front().second <= 0
                   ? "None" : totals.rankedFlavors.front().first)
           << "\nLeast Popular Flavor: " << totals.leastPopularFlavor
           << "\nMost Popular Topping: "
           << (totals.rankedToppings.empty() || totals.rankedToppings.front().second <= 0
                   ? "None" : totals.rankedToppings.front().first)
           << "\nLeast Popular Topping: " << totals.leastPopularTopping
           << "\nMost Profitable Topping: Unavailable"
           << "\nBest Selling Cup Size: " << totals.rankedCupSizes.front().first
           << "\nNet Profit: " << formatMoney(totals.netProfitCents)
           << "\nStatus: " << (totals.netProfitCents > 0 ? "PROFITABLE DAY"
                                   : totals.netProfitCents < 0 ? "LOSS" : "BREAK EVEN")
           << '\n';
}
void writeReportTransactions(ostream& report, const ReportBatch& batch)
{
    report << "\nTRANSACTIONS\n";
    for (const SaleSummary& sale : batch.sales)
    {
        report << "Order " << sale.order.orderNumber << " (" << sale.order.date << ")\n"
               << "  Size: " << sale.order.cupSize
               << "; Flavor: " << sale.order.flavor.name
               << "; Yogurt: " << sale.yogurtWeight << " oz\n"
               << "  Toppings:";
        if (sale.order.toppings.empty()) report << " none";
        for (const ToppingSelection& selection : sale.order.toppings)
        {
            report << " " << selection.topping.name << " (" << selection.scoops << " scoops)";
        }
        report << "\n  Subtotal: " << formatMoney(sale.subtotalCents)
               << "; Ingredient Cost: " << formatMoney(sale.costCents)
               << "; Gross Profit: " << formatMoney(sale.subtotalCents - sale.costCents)
               << "\n  Total ingredients: " << sale.order.expectedWeight << " oz"
               << "; Final weight: " << sale.order.actualWeight << " oz\n";
    }
}

// MANAGER REPORT FUNCTIONS
void generateManagerReport(const vector<Ingredient>& ingredients, const BusinessRules& rules)
{
    vector<SaleSummary> history;
    int checkpoint;
    if (!loadSalesHistory(history) || !loadLastReportedOrderNumber(checkpoint) ||
        !validateCheckpoint(checkpoint, history))
    {
        return;
    }
    ReportBatch batch;
    set<string> previouslyChargedDates;
    for (const SaleSummary& sale : history)
    {
        if (sale.order.orderNumber > checkpoint) batch.sales.push_back(sale);
        else previouslyChargedDates.insert(sale.order.date);
    }
    if (batch.sales.empty())
    {
        cout << "There are no unreported sales.\n";
        return;
    }
    if (!getLocalDate(batch.reportDate)) return;
    const int first = batch.sales.front().order.orderNumber;
    const int last = batch.sales.back().order.orderNumber;
    if (!reportRangeAvailable(first, last)) return;
    ReportTotals totals;
    if (!buildReportTotals(batch, ingredients, rules, previouslyChargedDates, totals)) return;
    ostringstream report;
    report << fixed << setprecision(2);
    writeReportHeaderAndFinancials(report, batch, totals);
    writeReportPopularity(report, totals);
    writeReportWeightAndHighlights(report, rules, totals);
    writeReportTransactions(report, batch);
    report << "\nTOTALS\nRevenue: " << formatMoney(totals.revenueCents)
           << "\nGross Profit: " << formatMoney(totals.grossProfitCents)
           << "\nNumber Of Orders: " << batch.sales.size() << '\n';
    const string filename = "ManagerReport_" + to_string(first) + "_" + to_string(last) + ".txt";
    if (!writeExclusiveFile(filename, report.str())) return;
    if (!saveLastReportedOrderNumber(last))
    {
        cerr << "Error: " << filename << " was saved, but the report checkpoint was not updated. "
             << "Resolve this before generating another report.\n";
        return;
    }
    cout << "Management report saved: " << filename << '\n';
}

// MAIN MENU FUNCTIONS
void displayMainMenu()
{
    cout << "\nMAC'S FROZEN YOGURT POS\n"
         << "1. New Order\n"
         << "2. End Of Day Report\n"
         << "3. Yesterday's Sales (Generate Test Data)\n"
         << "4. Exit\n"
         << "Choice: ";
}
void yesterdaysSales(const vector<Ingredient>& ingredients, const BusinessRules& rules)
{
    vector<Order> orders;
    if (!loadTestOrders(ingredients, rules, orders)) { return; }
    string yesterday;
    if (!getYesterdayDate(yesterday)) { return; }
    for (Order& order : orders)
    {
        order.date = yesterday;
        order.actualWeight = order.expectedWeight + 0.99;
        SaleSummary preview;
        bool prepared = false;
        try
        {
            prepared = prepareSale(order, rules, ingredients, preview);
        }
        catch (const overflow_error& error)
        {
            cerr << "Error: " << error.what()
                 << " No test orders were generated.\n";
            return;
        }
        if (!prepared)
        {
            cerr << "Error: test-order batch contains a sale that cannot be "
                 << "calculated; no test orders were generated.\n";
            return;
        }
    }
    vector<SaleSummary> history;
    map<string, long long> inventory;
    int checkpoint;
    int nextOrderNumber;
    if (!loadSalesHistory(history) ||
        !calculateToppingInventory(history, rules, inventory) ||
        !loadLastReportedOrderNumber(checkpoint) ||
        !validateCheckpoint(checkpoint, history) ||
        !loadNextOrderNumber(nextOrderNumber) ||
        !checkSaleNumber(nextOrderNumber, history))
    {
        return;
    }
    if (orders.size() >
        static_cast<size_t>(numeric_limits<int>::max() - nextOrderNumber))
    {
        cerr << "Error: test order batch exceeds the available order numbers.\n";
        return;
    }
    const int lastOrderNumber =
        nextOrderNumber + static_cast<int>(orders.size()) - 1;
    int firstUnreportedOrder = nextOrderNumber;
    for (const SaleSummary& sale : history)
    {
        if (sale.order.orderNumber > checkpoint)
        {
            firstUnreportedOrder = sale.order.orderNumber;
            break;
        }
    }
    if (!reportRangeAvailable(firstUnreportedOrder, lastOrderNumber)) { return; }
    for (size_t i = 0; i < orders.size(); ++i)
    {
        const string receiptName =
            "customer-receipt-" + to_string(nextOrderNumber + static_cast<int>(i)) + ".txt";
        error_code error;
        bool exists = filesystem::exists(receiptName, error);
        if (error)
        {
            cerr << "Error: could not inspect " << receiptName << ": "
                 << error.message() << ".\n";
            return;
        }
        if (exists)
        {
            cerr << "Error: " << receiptName
                 << " already exists; no test orders were generated.\n";
            return;
        }
    }
    for (const Order& order : orders)
    {
        for (const ToppingSelection& selection : order.toppings)
        {
            auto stock = inventory.emplace(
                selection.topping.name,
                static_cast<long long>(rules.startingToppingInventory)).first;
            if (stock->second < selection.scoops)
            {
                cerr << "Error: insufficient " << selection.topping.name
                     << " inventory for the test-order batch; no test orders "
                     << "were generated.\n";
                return;
            }
            stock->second -= selection.scoops;
        }
    }
    size_t completed = 0;
    for (Order& order : orders)
    {
        if (!saveConfirmedOrder(order, ingredients, rules, yesterday))
        {
            cerr << "Error: test-order generation stopped after " << completed
                 << " of " << orders.size()
                 << " orders. Completed sales remain recorded; resolve the "
                 << "reported issue before retrying.\n";
            return;
        }
        ++completed;
    }
    cout << completed << " simulated orders saved for " << yesterday << ".\n";
    generateManagerReport(ingredients, rules);
}

// MAIN
int main()
{
    // seed random number generator
    srand(static_cast<unsigned int>(time(nullptr)));
    // load business rules from text file
    BusinessRules rules{};
    if (!loadBusinessRules(rules)) { return 1; }
    vector<Ingredient> ingredients;
    if (!loadIngredients(ingredients)) { return 1; }
    cout << "Yogurt flavors:\n";
    for (const Ingredient& ingredient : ingredients)
    {
        if (ingredient.type == "Yogurt Flavor") { cout << "- " << ingredient.name << '\n'; }
    }
    cout << "\nToppings:\n";
    for (const Ingredient& ingredient : ingredients)
    {
        if (ingredient.type == "Topping") { cout << "- " << ingredient.name << '\n'; }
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
            generateManagerReport(ingredients, rules);
            break;
        case '3':
            yesterdaysSales(ingredients, rules);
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
