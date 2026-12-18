 
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>

// Person 1
void passwordStrengthChecker();
void passwordScoreAndTips();
void passwordGenerator();

// Person 2
void crackTimeEstimate();
void cipherLab();
void bruteForceDemo();

 // Website versions
std::string passwordStrengthResult(const std::string& password);
std::string passwordScoreResult(const std::string& password);
std::string passwordGeneratorResult(int length);
std::string crackTimeResult(const std::string& password);
std::string cipherResult(const std::string& message, int shift, int choice);
std::string bruteForceResult(const std::string& password);
#endif
