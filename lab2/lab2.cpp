/** \file bugExample.cpp
 *  \brief     A little with logical bugs in it
 *  \details   This program is littered with logical bugs. Your task is the
 *              following:
 *                1) Compile and run the program.
 *                2) For each bug you find you must fix the bug then commit
 *                   the code with a comment on the fix you did
 *                3) There are a four functions that are not completed, you need to
 *                   complete them and also update the menu and the main function
 *  \author    Harald Gjermundrod
 *  \version   0.1
 *  \date      20/10/2025
 *  \bug       Many logical bugs (ALL FIXED - Part 2 completed)
 *  \copyright University of Nicosia.
 */

#include <iostream>
#include <cassert>
#include <cstdlib>   // For rand() and srand()
#include <ctime>     // For time()
using namespace std;

// Function prototypes
int printMenu();
void fillInArray(int[], const int);
void multArrays(const int[], const int[], int[], const int);
void displayArray(const int[], const int);
int sumOddArray(const int[], const int);
bool isAllPositive(const int[], const int);
bool avgOddArray(const int[], const int, int&);
void revertNumbers(int arr[], const int size);

/**
 * <code>main</code> is the main function of this program.
 * <BR>
 * @return Returns 0 if success, any other value otherwise.
 */
int main() {
    int choice;
    const int SIZE = 10;

    // Task 1 (Part 2): Initialize price array with random numbers [10–50]
    srand(time(NULL));                    // Only call once
    int price[SIZE];
    for (int i = 0; i < SIZE; ++i) {
        price[i] = 10 + (rand() % 41);     // random between 10 and 50
    }

    // Declare array quantity and total
    int quantity[SIZE], total[SIZE];

    // Interactive menu
    do {
        choice = printMenu();

        switch (choice) {
            // Enter quantity
        case 1:
            fillInArray(quantity, SIZE);
            break;
            // Calculate total
        case 2:
            multArrays(quantity, price, total, SIZE);
            break;
            // Print total
        case 3:
            displayArray(total, SIZE);
            break;

            // === NEW MENU OPTIONS (Step 5) ===
        case 4:                               // Sum of odd numbers
            cout << "\nSum of odd numbers = " << sumOddArray(price, SIZE) << endl;
            break;
        case 5:                               // Check if all positive
            cout << (isAllPositive(price, SIZE) ? "\nAll numbers are positive" : "\nNot all numbers are positive") << endl;
            break;
        case 6:                               // Average of odd numbers
        {
            int avg = 0;
            if (avgOddArray(price, SIZE, avg))
                cout << "\nAverage of odd numbers = " << avg << endl;
            else
                cout << "\nNo odd numbers in the array" << endl;
        }
        break;
        case 7:                               // Revert numbers (in place on price)
            revertNumbers(price, SIZE);
            cout << "\nNumbers have been reverted (in place)." << endl;
            break;

            // Exit
        case 0:
            break;
        default:
            assert(true);
        }
    } while (choice != 0);

    cout << "\nHave a nice day:)" << endl;
    return 0;
}

/**
 * <code>printMenu</code> shows a menu and accepts the choice
 * from the user which is returned.
 * <BR>
 * @return Returns the menu choice
 */
int printMenu() {
    int choice;

    do {
        cout << "\n == MENU ==";
        cout << "\n1) Enter quantity";
        cout << "\n2) Calculate total";
        cout << "\n3) Print total";
        cout << "\n4) Sum of odd numbers in price";
        cout << "\n5) Check if all numbers are positive";
        cout << "\n6) Average of odd numbers in price";
        cout << "\n7) Revert numbers in price";
        cout << "\n0) Exit";

        cout << "\nEnter the choice: ";
        cin >> choice;

        if (choice < 0 || choice > 7) {
            cout << "\nWrong choice, try again.";
        }
    } while (choice < 0 || choice > 7);
    return choice;
}

/**
 * <code>fillInArray</code> is a function that will
 * fill in the elements of an array.
 * <BR>
 * @param arr The array to be filled in.
 * @param size The size of the array.
 */
void fillInArray(int arr[], const int size) {
    assert(size > 1);

    for (int i = 0; i < size; ++i) {
        cout << "\nEnter an element for the array at " << i << ": ";
        cin >> arr[i];
    }
}

/**
 * <code>multArrays</code> multiplies the value of elements of the source array
 * to the corresponding value at the destination array. NOTE: precondition
 * is that the arrays have the same size.
 * <BR>
 * @param arrQuantity quantity array
 * @param arrPrice price array
 * @param arrTotal total array (result)
 * @param size The size of the arrays.
 */
void multArrays(const int arrQuantity[], const int arrPrice[], int arrTotal[], const int size) {
    assert(size > 0);

    const double VAT = 0.21;   // Task 2: 21% VAT constant

    for (int i = 0; i < size; ++i) {
        // Task 2: add VAT to the price
        double priceWithVAT = arrPrice[i] * (1 + VAT);
        arrTotal[i] = static_cast<int>(arrQuantity[i] * priceWithVAT);
    }
}

/**
 * <code>displayArray</code> prints the value of each of the elements of the
 * array. In addition the function sums up the value of all the elements and
 * print the total.
 * <BR>
 * @param arr The array containing the values
 * @param size The size of the array.
 */
void displayArray(const int arr[], int size) {
    int sum = 0;

    for (int i = 0; i < size; ++i) {
        cout << "\nValue at " << i << ": " << arr[i];
        sum += arr[i];
    }

    cout << "\nThe total is: " << sum << endl;
}

// Sums the odd numbers in the array and returns the result
int sumOddArray(const int arr[], const int size) {
    int sum = 0;
    for (int i = 0; i < size; ++i) {
        if (arr[i] % 2 != 0)
            sum += arr[i];
    }
    return sum;
}

// If all the values in the array are positive return true
bool isAllPositive(const int arr[], const int size) {
    for (int i = 0; i < size; ++i) {
        if (arr[i] <= 0)
            return false;
    }
    return true;
}

// Finds the average of all the odd numbers in the array and stores this in the last argument
// returns false if there are no odd numbers in the array, true otherwise.
bool avgOddArray(const int arr[], const int size, int& avgOdd) {
    int sum = 0;
    int count = 0;
    for (int i = 0; i < size; ++i) {
        if (arr[i] % 2 != 0) {
            sum += arr[i];
            count++;
        }
    }
    if (count == 0)
        return false;
    avgOdd = sum / count;
    return true;
}

// You revert the numbers (in place) of the array.
void revertNumbers(int arr[], const int size) {
    for (int i = 0; i < size / 2; ++i) {
        int temp = arr[i];
        arr[i] = arr[size - 1 - i];
        arr[size - 1 - i] = temp;
    }
}