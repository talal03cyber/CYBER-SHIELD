 // ===================== person1.cpp =====================
// Person 1: passwordStrengthChecker, passwordScoreAndTips, passwordGenerator
// NOTE: There is NO main() here. main.cpp already has it.

#include <iostream>      // lets us use cout (print) and cin (read input)
#include <string>        // lets us use the string type
#include <cstdlib>       // gives us rand() and srand() for random numbers
#include <ctime>         // gives us time() so the random numbers change each run
#include "functions.h"   // our shared header with the function declarations

using namespace std;     // so we can write cout instead of std::cout


// -------------------------------------------------------
// FUNCTION 1: passwordStrengthChecker
// Idea: check 5 rules (length, small letter, capital letter,
// digit, symbol), count how many pass, and warn if the
// password is a very common one.
// -------------------------------------------------------
void passwordStrengthChecker() {
    string password;                 // the password typed by the user
    string lowerPassword;            // a lowercase copy, used for the common-password check
    bool hasLower = false;           // true if we find a small letter
    bool hasUpper = false;           // true if we find a capital letter
    bool hasDigit = false;           // true if we find a number
    bool hasSymbol = false;          // true if we find any other character
    bool isCommon = false;           // true if the password is in our common list
    int points = 0;                  // how many rules the password passes (0 to 5)

    // a small list of very common passwords (an array of strings)
    string commonPasswords[] = {"password", "123456", "12345678", "qwerty", "abc123",
                                "letmein", "admin", "welcome", "iloveyou", "password1"};
    int commonCount = 10;            // how many passwords are in the list above

    cout << "\n=== Password Strength Checker ===\n";   // heading
    cout << "Enter a password: ";                      // ask for input
    cin >> password;                                   // read the password

    int length = password.length();  // number of characters in the password

    lowerPassword = password;        // start with a copy of the password
    for (int i = 0; i < length; i++) {                 // go through each character
        char ch = password[i];                         // take the character at position i

        if (ch >= 'a' && ch <= 'z') {                  // small letter?
            hasLower = true;                           // remember it
        } else if (ch >= 'A' && ch <= 'Z') {           // capital letter?
            hasUpper = true;                           // remember it
            lowerPassword[i] = ch + 32;                // turn it into a small letter for the copy
        } else if (ch >= '0' && ch <= '9') {           // digit?
            hasDigit = true;                           // remember it
        } else {                                       // anything else is a symbol
            hasSymbol = true;                          // remember it
        }
    }

    for (int i = 0; i < commonCount; i++) {            // check every common password
        if (lowerPassword == commonPasswords[i]) {     // does it match?
            isCommon = true;                           // yes, it is common
        }
    }

    if (length >= 8) {               // rule 1: at least 8 characters
        points++;                    // add one point
    }
    if (hasLower) {                  // rule 2: has a small letter
        points++;
    }
    if (hasUpper) {                  // rule 3: has a capital letter
        points++;
    }
    if (hasDigit) {                  // rule 4: has a digit
        points++;
    }
    if (hasSymbol) {                 // rule 5: has a symbol
        points++;
    }

    if (isCommon) {                  // common-password warning
        cout << "WARNING: This is a very common password! Hackers try it first." << endl;
        cout << "Strength: Weak" << endl;              // common passwords are always weak
    } else if (points <= 2) {        // 0 to 2 rules passed
        cout << "Strength: Weak" << endl;
    } else if (points <= 4) {        // 3 or 4 rules passed
        cout << "Strength: Medium" << endl;
    } else {                         // all 5 rules passed
        cout << "Strength: Strong" << endl;
    }

    cout << "Rules passed: " << points << " out of 5" << endl;   // show the count
    return ;
}


// -------------------------------------------------------
// FUNCTION 2: passwordScoreAndTips
// Idea: give the password a score out of 100 and print a
// tip for every rule that is missing.
// -------------------------------------------------------
void passwordScoreAndTips() {
    string password;                 // the password typed by the user
    bool hasLower = false;           // true if we find a small letter
    bool hasUpper = false;           // true if we find a capital letter
    bool hasDigit = false;           // true if we find a number
    bool hasSymbol = false;          // true if we find any other character
    int score = 0;                   // the final score (0 to 100)

    cout << "\n=== Password Score and Tips ===\n";   // heading
    cout << "Enter a password: ";                    // ask for input
    cin >> password;                                 // read the password

    int length = password.length();  // number of characters

    for (int i = 0; i < length; i++) {               // go through each character
        char ch = password[i];                       // take the character

        if (ch >= 'a' && ch <= 'z') {                // small letter?
            hasLower = true;
        } else if (ch >= 'A' && ch <= 'Z') {         // capital letter?
            hasUpper = true;
        } else if (ch >= '0' && ch <= '9') {         // digit?
            hasDigit = true;
        } else {                                     // symbol
            hasSymbol = true;
        }
    }

    if (length >= 8) {               // 8 or more characters gives 25 points
        score = score + 25;
    }
    if (length >= 12) {              // 12 or more gives 15 extra points
        score = score + 15;
    }
    if (hasLower) {                  // small letter gives 15 points
        score = score + 15;
    }
    if (hasUpper) {                  // capital letter gives 15 points
        score = score + 15;
    }
    if (hasDigit) {                  // digit gives 15 points
        score = score + 15;
    }
    if (hasSymbol) {                 // symbol gives 15 points
        score = score + 15;
    }

    cout << "Your score: " << score << " / 100" << endl;   // show the score

    if (score < 40) {                // low score
        cout << "Rating: Weak" << endl;
    } else if (score < 75) {         // middle score
        cout << "Rating: Medium" << endl;
    } else {                         // high score
        cout << "Rating: Strong" << endl;
    }

    cout << "\nTips:" << endl;       // start the tips section

    if (length < 8) {                // too short
        cout << "- Use at least 8 characters." << endl;
    }
    if (length < 12) {               // could be longer
        cout << "- Use 12 or more characters for better security." << endl;
    }
    if (!hasLower) {                 // no small letters
        cout << "- Add lowercase letters (a-z)." << endl;
    }
    if (!hasUpper) {                 // no capital letters
        cout << "- Add uppercase letters (A-Z)." << endl;
    }
    if (!hasDigit) {                 // no digits
        cout << "- Add numbers (0-9)." << endl;
    }
    if (!hasSymbol) {                // no symbols
        cout << "- Add symbols like ! @ # $ %." << endl;
    }
    if (score == 100) {              // nothing is missing
        cout << "- Great job! Your password follows all the tips." << endl;
    }
    return;
}

// Website version of Password Score and Tips
string passwordScoreResult(const string& password)
{
    bool hasLower = false;
    bool hasUpper = false;
    bool hasDigit = false;
    bool hasSymbol = false;

    int score = 0;
    int length = password.length();

    for (int i = 0; i < length; i++)
    {
        char ch = password[i];

        if (ch >= 'a' && ch <= 'z')
            hasLower = true;
        else if (ch >= 'A' && ch <= 'Z')
            hasUpper = true;
        else if (ch >= '0' && ch <= '9')
            hasDigit = true;
        else
            hasSymbol = true;
    }

    if (length >= 8) score += 25;
    if (length >= 12) score += 15;
    if (hasLower) score += 15;
    if (hasUpper) score += 15;
    if (hasDigit) score += 15;
    if (hasSymbol) score += 15;

    string result = "Your score: " + to_string(score) + " / 100\n";

    if (score < 40)
        result += "Rating: Weak\n";
    else if (score < 75)
        result += "Rating: Medium\n";
    else
        result += "Rating: Strong\n";

    result += "\nTips:\n";

    if (length < 8)
        result += "- Use at least 8 characters.\n";

    if (length < 12)
        result += "- Use 12 or more characters for better security.\n";

    if (!hasLower)
        result += "- Add lowercase letters (a-z).\n";

    if (!hasUpper)
        result += "- Add uppercase letters (A-Z).\n";

    if (!hasDigit)
        result += "- Add numbers (0-9).\n";

    if (!hasSymbol)
        result += "- Add symbols like ! @ # $ %.\n";

    if (score == 100)
        result += "- Great job! Your password follows all the tips.\n";

    return result;
}



// -------------------------------------------------------
// FUNCTION 3: passwordGenerator
// Idea: build a random password that has at least one small
// letter, capital letter, digit and symbol, then mix it up.
// -------------------------------------------------------
void passwordGenerator() {
    int length;                      // how long the password should be
    string password = "";            // the generated password, starts empty
    string lower = "abcdefghijklmnopqrstuvwxyz";     // all small letters
    string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";     // all capital letters
    string digits = "0123456789";                    // all digits
    string symbols = "!@#$%^&*?";                    // some symbols
    string all = lower + upper + digits + symbols;   // join all of them together

    cout << "\n=== Password Generator ===\n";        // heading
    cout << "Enter password length (8 to 30): ";     // ask for the length
    cin >> length;                                   // read the length

    while (length < 8 || length > 30) {              // keep asking if it is out of range
        cout << "Invalid length. Enter a number from 8 to 30: ";
        cin >> length;                               // read again
    }

    srand(time(0));                  // start the random generator using the current time

    password = password + lower[rand() % lower.length()];     // add 1 random small letter
    password = password + upper[rand() % upper.length()];     // add 1 random capital letter
    password = password + digits[rand() % digits.length()];   // add 1 random digit
    password = password + symbols[rand() % symbols.length()]; // add 1 random symbol

    for (int i = 4; i < length; i++) {                        // fill the remaining spaces
        password = password + all[rand() % all.length()];     // add 1 random character from all
    }

    for (int i = 0; i < length; i++) {               // mix up the characters
        int j = rand() % length;                     // pick a random position
        char temp = password[i];                     // save the character at position i
        password[i] = password[j];                   // copy the character from position j
        password[j] = temp;                          // put the saved character at position j
    }

    cout << "Generated password: " << password << endl;   // show the result
    return;
}  

// Website version of Password Strength Checker
string passwordStrengthResult(const string& password)
{
    bool hasLower = false;
    bool hasUpper = false;
    bool hasDigit = false;
    bool hasSymbol = false;
    bool isCommon = false;

    int points = 0;
    int length = password.length();

    string lowerPassword = password;

    string commonPasswords[] = {
        "password", "123456", "12345678", "qwerty", "abc123",
        "letmein", "admin", "welcome", "iloveyou", "password1"
    };

    // Check every character
    for (int i = 0; i < length; i++)
    {
        char ch = password[i];

        if (ch >= 'a' && ch <= 'z')
        {
            hasLower = true;
        }
        else if (ch >= 'A' && ch <= 'Z')
        {
            hasUpper = true;
            lowerPassword[i] = ch + 32;
        }
        else if (ch >= '0' && ch <= '9')
        {
            hasDigit = true;
        }
        else
        {
            hasSymbol = true;
        }
    }

    // Check common passwords
    for (int i = 0; i < 10; i++)
    {
        if (lowerPassword == commonPasswords[i])
        {
            isCommon = true;
        }
    }

    // Calculate points
    if (length >= 8) points++;
    if (hasLower) points++;
    if (hasUpper) points++;
    if (hasDigit) points++;
    if (hasSymbol) points++;

    // Prepare website result
    string result = "";

    if (isCommon)
    {
        result += "WARNING: This is a very common password!\n";
        result += "Strength: Weak\n";
    }
    else if (points <= 2)
    {
        result += "Strength: Weak\n";
    }
    else if (points <= 4)
    {
        result += "Strength: Medium\n";
    }
    else
    {
        result += "Strength: Strong\n";
    }

    result += "Rules passed: " + to_string(points) + " out of 5";

    return result;
}

// Website version of Password Generator
string passwordGeneratorResult(int length)
{
    string password = "";

    string lower = "abcdefghijklmnopqrstuvwxyz";
    string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string digits = "0123456789";
    string symbols = "!@#$%^&*?";

    string all = lower + upper + digits + symbols;

    if (length < 8 || length > 30)
    {
        return "Invalid length! Enter a number from 8 to 30.";
    }

    srand(time(0));

    password += lower[rand() % lower.length()];
    password += upper[rand() % upper.length()];
    password += digits[rand() % digits.length()];
    password += symbols[rand() % symbols.length()];

    for (int i = 4; i < length; i++)
    {
        password += all[rand() % all.length()];
    }

    for (int i = 0; i < length; i++)
    {
        int j = rand() % length;

        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    return password;
}
