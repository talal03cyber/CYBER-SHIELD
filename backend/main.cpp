 #include <iostream>
#include "functions.h"
using namespace std;

int main()
{
    int choice;

    do
    {
        cout << "\n===== PASSWORD SECURITY PROJECT =====" << endl;

        cout << "1. Password Strength Checker" << endl;
        cout << "2. Password Score and Tips" << endl;
        cout << "3. Password Generator" << endl;
        cout << "4. Crack Time Estimate" << endl;
        cout << "5. Cipher Lab" << endl;
        cout << "6. Brute Force Demonstration" << endl;
        cout << "0. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                passwordStrengthChecker();
                break;

            case 2:
                passwordScoreAndTips();
                break;

            case 3:
                passwordGenerator();
                break;

            case 4:
                crackTimeEstimate();
                break;

            case 5:
                cipherLab();
                break;

            case 6:
                bruteForceDemo();
                break;

            case 0:
                cout << "Exiting project. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 0);

    return 0;
}