// Name: Mac McCoy
// Date: 2026-11-22
// Program Name: Arrays Exercise
// Program Description: Displays an array, doubles its odd values, and displays the modified array.

#include <iostream>

using namespace std;

int main()
{
    // Store the required values in an integer array.
    int numbers[10] = {42, 9, 23, 101, 99, 22, 13, 5, 77, 28};

    // Display the original array values in order.
    cout << "Original Array:" << endl;
    for (int i = 0; i < 10; i++)
    {
        cout << numbers[i] << " ";
    }
    cout << endl;

    // Double each odd value and store it in the same array position.
    for (int i = 0; i < 10; i++)
    {
        if (numbers[i] % 2 != 0)
        {
            numbers[i] *= 2;
        }
    }

    // Display the modified array values in order.
    cout << "Modified Array:" << endl;
    for (int i = 0; i < 10; i++)
    {
        cout << numbers[i] << " ";
    }
    cout << endl;

    return 0;
}
