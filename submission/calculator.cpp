#include "calculator.h"
//файл calculator.cpp

// Реализуйте здесь методы класса.
void Calculator::Set(Number n){
    now_number_=n;
}
Number Calculator::GetNumber() const{
    return now_number_;
}
void Calculator::Add(Number n){
    now_number_+=n;
}
void Calculator::Sub(Number n){
    now_number_-=n;
}
void Calculator::Div(Number n){
    now_number_=now_number_/n;
}
void Calculator::Mul(Number n){
    now_number_=now_number_*n;
}
void Calculator::Pow(Number n){
    now_number_=pow(now_number_,n);
}
void Calculator::Save(){
    memory_=now_number_;
    full_memory_=true;
}
void Calculator::Load(){
    now_number_=memory_;
}
bool Calculator::HasMem() const{
    return full_memory_;
}
std::string Calculator::GetNumberRepr() const{
    return (std::to_string(now_number_));
}
bool Calculator::ReadNumber( std::istream& input,Number& num1) const{//читает число и выводит сообщение об ошибке
    if (!(input >> num1)) {
        // Вывод ошибки.
        std::cerr << "Error: Numeric operand expected" << std::endl;

        input.clear();//очищение ввода
        return false;//выход из программы
    }
    return true;
}


bool Calculator::Operation(std::istream& input, const std::string op, Number& num1, Number& num2) {//проверка операций
    if (op == "+") {
        if (!(ReadNumber(input,num2)))return false;
        Add(num2);

    }
    else if (op == "-") {
        if (!(ReadNumber(input,num2)))return false;
        Sub(num2);

    }
    else if (op == "*") {
        if (!(ReadNumber(input,num2)))return false;
        Mul(num2);

    }
    else if (op == "/") {
        if (!(ReadNumber(input,num2)))return false;
        if (num2 == 0) {
            num1 = INFINITY; // Обозначаем num1 как бесконечность
        }
        else {
            Div(num2); // Обычное деление

        }
    }
    else if (op == "**") {
        if (!(ReadNumber(input,num2)))return false;
        Pow(num2);
    }
    else if (op == ":") {
        if (!(ReadNumber(input,num2)))return false;
        else {
            Set(num2); // Установка num1 равным new_value
        }
    }

    else {
        std::cerr << "Error: Unknown token " << op << std::endl;//если операция не соответствует, то выводим ошибку
        return false;
    }
    return true;
}



bool Calculator::OperationResult(const std::string op) {//проверка результирующих операций
    if (op == "q") {//если этот символ то прекращаем программу
        return false;
    }
    else if (op == "=") {//если этот то вывод текущего числа
        std::cout << GetNumberRepr() << std::endl;

    }
    else if (op == "c") {//вывод нуля
        Set(0);

    }
    else if (op == "s") {
        Save();//сохранение числа

    }
    else if (op == "l") {//возврат из памяти
        if (HasMem()) {//если память пуста, то вывод ошибки
            Load();

        }
        else {
            std::cerr << "Error: Memory is empty";
            return false;
        }
    }
    else {
        std::cerr << "Error: Unknown token " << op << std::endl;//если операция не соответствует, то выводим ошибку
        return false;
    }
    return true;
}


bool RunCalculatorCycle() {
    Calculator calc;
    Number num1;
    Number num2;
    std::string op;
    std::vector <std::string> Op = { "+","-","*", "/" ,"",":" };

    if (!calc.ReadNumber(std::cin,num1))return false;
    calc.Set(num1);
    while (std::cin >> op) {
        bool isOperation = false;
        for (std::string& s : Op) {
            if (op == s) {
                isOperation = true;
                break;
            }
        }
        if (isOperation) {
            if (!calc.Operation(std::cin,op, num1, num2)) {
                return false;
            }
        }
        else {
            if (!calc.OperationResult(op)) {
                return false;
            }
        }
    }
    return true;
}
