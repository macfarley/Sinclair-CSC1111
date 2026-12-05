// Name: Mac McCoy
// Date: 2026-11-22
// Program Name: Arrays Exercise 2
// Program Description: Collects 10 numbers and displays each number multiplied by its index.

#include <iostream>

using namespace std;

// Multiplies each original value by its index and displays the results.
void multiplyByIndex(const int originalArray[10]);

int main()
{
    int numbers[10];

    // Collect 10 numbers from the user.
    for (int i = 0; i < 10; i++)
    {
        cout << "Enter number " << i + 1 << ": ";
        if (!(cin >> numbers[i]))
        {
            cerr << "Error: Please enter a valid whole number." << endl;
            return 1;
        }
    }

    // Display the original array.
    cout << "Original Array:" << endl;
    for (int i = 0; i < 10; i++)
    {
        cout << numbers[i] << " ";
    }
    cout << endl;

    // Pass the original array to the processing function.
    multiplyByIndex(numbers);

    return 0;
}

// Store each value multiplied by its index in a local array, then display it.
void multiplyByIndex(const int originalArray[10])
{
    int modifiedArray[10];

    for (int i = 0; i < 10; i++)
    {
        modifiedArray[i] = originalArray[i] * i;
    }

    cout << "Modified Array:" << endl;
    for (int i = 0; i < 10; i++)
    {
        cout << modifiedArray[i] << " ";
    }
    cout << endl;
}

/* Test Data
Case | Input values                  | Expected original array       | Expected modified array
-----|-------------------------------|-------------------------------|------------------------------
1    | 1 2 3 4 5 6 7 8 9 10         | 1 2 3 4 5 6 7 8 9 10         | 0 2 6 12 20 30 42 56 72 90
2    | 0 0 0 0 0 0 0 0 0 0           | 0 0 0 0 0 0 0 0 0 0           | 0 0 0 0 0 0 0 0 0 0
3    | -1 -2 -3 -4 -5 -6 -7 -8 -9 -10| -1 -2 -3 -4 -5 -6 -7 -8 -9 -10| 0 -2 -6 -12 -20 -30 -42 -56 -72 -90
4    | 5 0 -2 7 1 -3 4 2 -1 6         | 5 0 -2 7 1 -3 4 2 -1 6         | 0 0 -4 21 4 -15 24 14 -8 54

Each case enters 10 whole numbers when prompted. Case 1 checks increasing
positive values and confirms that index 0 produces 0. Case 2 checks zero
values, case 3 checks negative values, and case 4 checks a mixed array.
*/
