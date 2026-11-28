#pragma once
//файл calculator.h
#include <iostream>
#include <string>
#include <cmath>
#include <vector>

using Number = double;
class Calculator{
public:
    void Set(Number n);
    Number GetNumber() const;

    void Add(Number n);
    void Sub(Number n);
    void Div(Number n);
    void Mul(Number n);
    void Pow(Number n);

    void Save();
    void Load();
    bool HasMem() const;
    std::string GetNumberRepr() const;

    bool ReadNumber(std::istream& input, Number& num1) const;
    bool Operation(std::istream& input, const std::string op, Number& num1, Number& num2);
    bool OperationResult(const std::string op);
private:
    Number now_number_=0;//
    Number memory_=0;//
    bool full_memory_=false;

};
bool RunCalculatorCycle();

