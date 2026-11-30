// Name: Mac McCoy
// Date: 2026-11-23
// Program Name: 2D Arrays and Vectors
// Description: Displays red pixel values, calculates their average, and lists locations with no red.

#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int ROWS = 6;
const int COLS = 8;

double calculateAverageRed(const int pixels[][COLS], int rows);
vector<string> findNoRedLocations(const int pixels[][COLS], int rows);

int main()
{
    int pixels[ROWS][COLS] = {
        {240, 74, 31, 116, 204, 35, 243, 1},
        {107, 33, 235, 93, 0, 55, 67, 165},
        {0, 157, 18, 4, 121, 170, 14, 36},
        {242, 0, 60, 36, 187, 114, 137, 16},
        {29, 243, 14, 6, 187, 69, 0, 148},
        {23, 51, 166, 236, 37, 29, 119, 96}
    };

    // Display each row of red pixel values.
    cout << "Red Pixel Data" << endl;
    for (int row = 0; row < ROWS; row++)
    {
        for (int column = 0; column < COLS; column++)
        {
            cout << pixels[row][column] << ", ";
        }
        cout << endl;
    }

    double averageRed = calculateAverageRed(pixels, ROWS);
    vector<string> noRedLocations = findNoRedLocations(pixels, ROWS);

    cout << "Average red value: " << averageRed << endl;
    cout << "Locations with No Red" << endl;
    for (const string& location : noRedLocations)
    {
        cout << location << endl;
    }

    return 0;
}

// Average all red values in the array.
double calculateAverageRed(const int pixels[][COLS], int rows)
{
    double totalRed = 0;
    int pixelCount = 0;

    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < COLS; column++)
        {
            totalRed += pixels[row][column];
            pixelCount++;
        }
    }

    return (totalRed) / pixelCount;
}

// Store the row and column of each zero-valued pixel.
vector<string> findNoRedLocations(const int pixels[][COLS], int rows)
{
    vector<string> locations;

    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < COLS; column++)
        {
            if (pixels[row][column] == 0)
            {
                locations.push_back(to_string(row) + "," + to_string(column));
            }
        }
    }

    return locations;
}

/* Reflection Paragraph
In this activity, I used a two-dimensional array to store and organize the red pixel values into rows and columns. I used nested loops to visit every element in the array so I could display the data and calculate the average red value. The part that was most interesting to me was working with vectors, because I started to understand them as being more similar to Python lists or JavaScript arrays that can grow as needed. That made it easier for me to understand why the program used a vector to store the coordinates of zero-valued pixels, since the number of matching locations was not known ahead of time. This project helped me better understand the difference between fixed-size arrays, which must have a set size when declared, and vectors, which can expand dynamically as data is added.
*/
