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
