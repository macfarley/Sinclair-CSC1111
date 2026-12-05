// Name: Mac McCoy
// Date: 2026-11-23
// Program Name: 2D Arrays and Vectors
// Description: Displays red pixel values, calculates their average, and lists locations with no red.  Each value of the array is one pixel's red intensity only, not full color.

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// These constants describe the fixed shape of the pixel grid. These are "global variables" because they are outside main.  They can be used anywhere in this program.
// ROWS is the number of horizontal rows; COLS is the number of values in each row.
// Constants make the dimensions easy to reuse without repeating unexplained numbers.
const int ROWS = 6;
const int COLS = 8;

// A 2D array parameter is written with empty brackets for the first dimension.
// The column count must be specified so C++ can determine how to step between rows.
// The rows parameter tells the function how many rows to visit.
// this is the prototype for the function that calculates the average red value, it's defined below main.
double calculateAverageRed(const int pixels[][COLS], int rows);
vector<string> findNoRedLocations(const int pixels[][COLS], int rows);

int main()
{
    // A two-dimensional array can be pictured as a table:
    // each nested brace group below is one row, and each number is one column.
    // The first index selects a row and the second index selects a column:
    // pixels[row][column]. Both indexes start at 0, not 1. so pixels[0][0] is top-left= 240.
    // The values are red-channel intensities for each pixel.
    int pixels[ROWS][COLS] = {
        {240, 74, 31, 116, 204, 35, 243, 1}, //row 0
        {107, 33, 235, 93, 0, 55, 67, 165}, //row 1
        {0, 157, 18, 4, 121, 170, 14, 36}, //row 2
        {242, 0, 60, 36, 187, 114, 137, 16}, //row 3
        {29, 243, 14, 6, 187, 69, 0, 148}, //row 4
        {23, 51, 166, 236, 37, 29, 119, 96} //row 5
        // columns 0-7
    };

    // Use an outer loop for the rows and an inner loop for the columns.
    // This nested-loop pattern visits each cell in a 2D array exactly once.
    cout << "Red Pixel Data" << endl;
    for (int row = 0; row < ROWS; row++)
    {
        for (int column = 0; column < COLS; column++)
        {
            // Access one cell using its row and column indexes.
            cout << pixels[row][column] << ", ";
        }
        // Move to a new output line after all columns in this row are printed.
        cout << endl;
    }

    // Pass the same array to each function. The functions receive it as a
    // read-only parameter, so they can examine the pixels without changing them.
    double averageRed = calculateAverageRed(pixels, ROWS);
    vector<string> noRedLocations = findNoRedLocations(pixels, ROWS);

    // The average is a double so the division can include a fractional result.
    cout << "Average red value: " << averageRed << endl;
    cout << "Locations with No Red" << endl;

    // A range-based for loop visits each string in the vector in order.
    // The const reference reads each existing string without making a copy.
    for (const string& location : noRedLocations)
    {
        cout << location << endl;
    }

    return 0;
}

double calculateAverageRed(const int pixels[][COLS], int rows)
{
    // The running total adds each pixel's red intensity.
    double totalRed = 0;
    // Count cells as we visit them so the average uses the actual number of pixels.
    int pixelCount = 0;

    // Visit every cell: the outer loop moves row by row, and the inner loop
    // visits each column in the current row.
    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < COLS; column++)
        {
            // Add this pixel's red value to the total.
            totalRed += pixels[row][column];
            pixelCount++;
        }
    }

    // dividing a double by an int gives a double result.
    return (totalRed) / pixelCount;
}

// vectors are dynamic arrays that can grow in size. It can hold any kind of element, in this case strings.
vector<string> findNoRedLocations(const int pixels[][COLS], int rows)
{
    // Unlike the fixed-size pixel array, a vector can grow as matching
    // locations are discovered. It starts empty and stores strings.
    vector<string> locations;

    // Search the complete 2D grid, checking one pixel at a time.
    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < COLS; column++)
        {
            // A red value of zero means this pixel has no red intensity.
            if (pixels[row][column] == 0)
            {
                // Convert each integer index to text and join them with a comma,
                // producing coordinates such as "2,5". push_back adds that
                // coordinate string to the end of the vector.
                locations.push_back(to_string(row) + "," + to_string(column));
            }
        }
    }

    // Return the completed vector to the caller. Returning it lets main
    // display all matching coordinates after the search function finishes.
    return locations;
}

/*Reflection Paragraph
In this activity, I used a two-dimensional array to store and organize the red pixel values into rows and columns. I used nested loops to visit every element in the array so I could display the data and calculate the average red value. The part that was most interesting to me was working with vectors, because I started to understand them as being more similar to Python lists or JavaScript arrays that can grow as needed. That made it easier for me to understand why the program used a vector to store the coordinates of zero-valued pixels, since the number of matching locations was not known ahead of time. This project helped me better understand the difference between fixed-size arrays, which must have a set size when declared, and vectors, which can expand dynamically as data is added.
*/