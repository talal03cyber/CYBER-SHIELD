 
#include "functions.h"
#include <cmath>
#include <iostream>
#include <string>
using namespace std;


void crackTimeEstimate()
{
    string password;
    int length;

    cout << "Enter your password: ";
    getline(cin >> ws, password);

    if (password.empty())
    {
        cout << "Password cannot be empty!" << endl;
        return;
    }

    length = password.length();

    cout << "Password length: " << length << endl;

    double combinations;
    combinations = pow(94, length);

    cout << "Possible combinations: " << combinations << endl;

    double guessesPerSecond = 1000000;
    double timeSeconds;

    timeSeconds = combinations / guessesPerSecond;

    cout << "Estimated cracking time: "
         << timeSeconds << " seconds" << endl;

    if (timeSeconds < 60)
    {
        cout << "Time in seconds: " << timeSeconds << endl;
    }
    else if (timeSeconds < 3600)
    {
        cout << "Time in minutes: " << timeSeconds / 60 << endl;
    }
    else if (timeSeconds < 86400)
    {
        cout << "Time in hours: " << timeSeconds / 3600 << endl;
    }
    else if (timeSeconds < 31536000)
    {
        cout << "Time in days: " << timeSeconds / 86400 << endl;
    }
    else
    {
        cout << "Time in years: " << timeSeconds / 31536000 << endl;
    }
}


void cipherLab()
{
    string message;
    int shift;

    cout << "Enter your message: ";
    getline(cin >> ws, message);

    cout << "Enter shift value: ";
    cin >> shift;

    if (shift < 0)
    {
        cout << "Shift cannot be negative!" << endl;
        return;
    }

    shift = shift % 26;
    int choice;

    cout << "\n1. Encryption" << endl;
    cout << "2. Decryption" << endl;

    cout << "Enter your choice: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice!" << endl;
        return;
    }

    if (choice == 2)
    {
        shift = 26 - (shift % 26);
    }

    for (int i = 0; i < message.length(); i++)
    {
        if (message[i] >= 'a' && message[i] <= 'z')
        {
            message[i] = (message[i] - 'a' + shift) % 26 + 'a';
        }
        else if (message[i] >= 'A' && message[i] <= 'Z')
        {
            message[i] = (message[i] - 'A' + shift) % 26 + 'A';
        }
    }

    if (choice == 1)
    {
        cout << "Encrypted message: " << message << endl;
    }
    else if (choice == 2)
    {
        cout << "Decrypted message: " << message << endl;
    }
}


void bruteForceDemo()
{
    string password;

    cout << "Enter a password (one digit from 0 to 9): ";
    cin >> password;

    string guess;
    bool found = false;

    for (int i = 0; i <= 9; i++)
    {
        guess = to_string(i);

        cout << "Trying: " << guess << endl;

        if (guess == password)
        {
            found = true;
            cout << "Password matched: " << guess << endl;
            break;
        }
    }

    if (found == false)
    {
        cout << "Password was not found!" << endl;
    }
}


// Website version of Crack Time Estimate
string crackTimeResult(const string& password)
{
    if (password.empty())
    {
        return "Please enter a password!";
    }

    int length = password.length();

    long double combinations = pow(94.0L, length);

    long double guessesPerSecond = 1000000;

    long double timeSeconds = combinations / guessesPerSecond;

    long double minutes = timeSeconds / 60;
    long double hours = minutes / 60;
    long double days = hours / 24;
    long double years = days / 365;

    string result = "Estimated Crack Time: ";

    if (timeSeconds < 60)
    {
        result += to_string((double)timeSeconds) + " seconds";
    }
    else if (minutes < 60)
    {
        result += to_string((double)minutes) + " minutes";
    }
    else if (hours < 24)
    {
        result += to_string((double)hours) + " hours";
    }
    else if (days < 365)
    {
        result += to_string((double)days) + " days";
    }
    else
    {
        result += to_string((double)years) + " years";
    }

    return result;
}


// Website version of Cipher Lab
string cipherResult(const string& message, int shift, int choice)
{
    if (message.empty())
    {
        return "Please enter a message!";
    }

    if (shift < 0)
    {
        return "Shift cannot be negative!";
    }

    if (choice != 1 && choice != 2)
    {
        return "Invalid choice!";
    }

    shift = shift % 26;

    if (choice == 2)
    {
        shift = 26 - shift;
    }

    string result = "";

    for (int i = 0; i < message.length(); i++)
    {
        char ch = message[i];

        if (ch >= 'A' && ch <= 'Z')
        {
            ch = (ch - 'A' + shift) % 26 + 'A';
        }
        else if (ch >= 'a' && ch <= 'z')
        {
            ch = (ch - 'a' + shift) % 26 + 'a';
        }

        result += ch;
    }

    return result;
}

// Website version of Brute Force Demo
string bruteForceResult(const string& password)
{
    if (password.length() != 1 ||
        password[0] < '0' || password[0] > '9')
    {
        return "Please enter exactly one digit (0 to 9)!";
    }

    string result = "Starting Brute Force Demo...\n\n";

    string guess;
    int attempts = 0;

    for (int i = 0; i <= 9; i++)
    {
        guess = to_string(i);
        attempts++;

        result += "Trying: " + guess + "\n";

        if (guess == password)
        {
            result += "\nPassword matched: " + guess;
            result += "\nTotal attempts: " + to_string(attempts);
            break;
        }
    }

    return result;
}

