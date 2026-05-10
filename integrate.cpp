#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

bool isRational(std::string function) {
    return false;
}

std::vector<std::string> splitString(std::string &function) {

    std::string newFunction;
    for (size_t i = 0; i < function.length(); ++i) {
        if (i > 0 && function[i] == '-') {
            newFunction += "+-";
        } else {
            newFunction += function[i];
        }
    }
    function = newFunction;

    std::vector<std::string> theSplitString;

    std::string tempStr;
    for (char symbol : function) {
        if (symbol == '+') {
            theSplitString.push_back(tempStr);
            tempStr.clear();
        } else {
            tempStr += symbol;
        }
    }

    if (!tempStr.empty()) {
        theSplitString.push_back(tempStr);
    }

    return theSplitString;
    
}

double getCoefficent(std::string &value) {
    std::string coeffStr;
    bool isNegative = (value[0] == '-');
    
    if (isNegative) {
        for (char c : value.substr(1)) {
                if (std::isdigit(c) || c == '.') {
                    coeffStr += c;
                } else {
                    break;
                }
        }
    } else {
        for (char c : value.substr(0)) {
                if (std::isdigit(c) || c == '.') {
                    coeffStr += c;
                } else {
                    break;
                }
        }
    }

    double coefficent;
    if (coeffStr.empty()) {
        coefficent = 1.0;
    } else {
        coefficent = std::stod(coeffStr);
    }
    
    if (isNegative) {
        coefficent *= -1;
    }
    return coefficent;
}

double getPower(std::string &value) {
    std::string power;
    bool is_negative = false;
    for (size_t i = value.length() - 1; i >= 0; i--) {
        if (std::isdigit(value[i]) || value[i] == '.') {
            power += value[i];
        } else if (value[i] == '-'){
            is_negative = true;
            break;
        } else {
            break;
        }
    }

    std::reverse(power.begin(), power.end());

    double new_power;
    if (power.empty()) {
        new_power = 1.0;  // Default power is 1 if no exponent found
    } else {
        new_power = std::stod(power);
    }

    if (is_negative) {
        new_power *= -1;
    }

    return new_power;
}

double integrateTerm(double &coe, double &pow, int &b, int &a) {
    const int numOfRects = 1000000;

    double change = (double)(b - a) / numOfRects;
    std::cout << change << "\n";

    double sum = 0.0;
    for (size_t i=1; i<=numOfRects; i++) {
        double x = (double) a + (i * change);
        sum += std::pow(x, pow) * coe;
    }
    return sum * change;
}


int main() {

    std::string inputFunction;
    int lowerLimit;
    int highLimit;
    std::cout << "what is your polynomial function?" << std::endl;
    std::cin >> inputFunction;
    std::cout << "what is your lower limit?" << std::endl;
    std::cin >> lowerLimit;
    std::cout << "what is your top limit?" << std::endl;
    std::cin >> highLimit;

    std::vector<std::string> splitFunction = splitString(inputFunction);
    
    double final_answer;
    for (std::string func : splitFunction) {
        double coefficent = getCoefficent(func);
        double power = getPower(func);
        double answer = integrateTerm(coefficent, power, highLimit, lowerLimit);
        final_answer += answer;
    }
    std::cout << final_answer << "\n";

    return 0;
}