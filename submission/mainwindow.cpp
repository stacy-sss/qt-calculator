#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDebug>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    ui->l_result->setText("0");
    ui->l_memory->setText("");
    ui->l_formula->setText("");
}

MainWindow::~MainWindow() {
    delete ui;
}

//нормализация чисел
QString RemoveTrailingZeroes(const QString &text) {
    for (qsizetype i = 0; i < text.size(); ++i) {
        if (text[i] != '0') {
            return text.mid(i);
        }
    }
    return "";
}

QString NormalizeNumber(const QString &text) {
    if (text.isEmpty()) {
        return "0";
    }
    if (text.startsWith('.')) {
        // Рекурсивный вызов.
        return NormalizeNumber("0" + text);
    }
    if (text.startsWith('-')) {
        // Рекурсивный вызов.
        return "-" + NormalizeNumber(text.mid(1));
    }
    if (text.startsWith('0') && !text.startsWith("0.")) {
        return NormalizeNumber(RemoveTrailingZeroes(text));
    }
    return text;
}

void MainWindow::SetText(const QString& text){
    input_number_=NormalizeNumber(text);//нормализация
    active_number_ = input_number_.toDouble();
    ui->l_result->setText(input_number_);//вывод
}
void MainWindow::AddText(const QString& suffix){
   input_number_+=suffix;//дописываем число
    SetText(input_number_);
}
QString OpToString(Operation op) {
    switch(op) {
    case Operation::NO_OPERATION: return "";
    case Operation::ADDITION: return "+";
    case Operation::DIVISION: return "÷";
    case Operation::MULTIPLICATION: return "×";
    case Operation::SUBTRACTION: return "−";
    case Operation::POWER: return "^";
    }
}
void MainWindow::SetOperation(Operation op){
    if(current_operation_ == Operation::NO_OPERATION){//если операция не выбрана
        calculator_.Set(active_number_);
        current_operation_=op;
        QString formula = QString::number(calculator_.GetNumber()) + " " + OpToString(op);
        ui->l_formula->setText(formula);
        input_number_="";
    }else{//если операция уже была выбрана
        current_operation_=op;
        QString formula = QString::number(calculator_.GetNumber()) + " " + OpToString(op);
        ui->l_formula->setText(formula);
        input_number_="";
    }
}


void MainWindow::on_tb_zero_clicked()
{
    AddText("0");
}


void MainWindow::on_tb_one_clicked()
{
    AddText("1");
}



void MainWindow::on_tb_two_clicked()
{
    AddText("2");
}


void MainWindow::on_tb_three_clicked()
{
    AddText("3");
}


void MainWindow::on_tb_four_clicked()
{
    AddText("4");
}


void MainWindow::on_tb_five_clicked()
{
    AddText("5");
}

void MainWindow::on_tb_six_clicked()
{
    AddText("6");
}


void MainWindow::on_tb_seven_clicked()
{
    AddText("7");
}


void MainWindow::on_tb_eight_clicked()
{
    AddText("8");
}


void MainWindow::on_tb_nine_clicked()
{
    AddText("9");
}


void MainWindow::on_tb_comma_clicked()
{
    for(int i=0;i<input_number_.length();i++){//проверка на наличие точки в строке
        if(input_number_[i]=='.'){
            return;
        }
    }
    AddText(".");
}



void MainWindow::on_tb_negate_clicked()
{
    if (input_number_.startsWith("-")){//убираем минус вначале если он есть
        input_number_=input_number_.mid(1);
        SetText(input_number_);
    }else{
        input_number_="-"+input_number_;//добавляем если нет
        SetText(input_number_);
    }
}


void MainWindow::on_tb_backspace_clicked()
{
    if(input_number_.isEmpty()){
        return;
    }else{
        input_number_.chop(1);//изменяем строку
        SetText(input_number_);
    }
}




void MainWindow::on_tb_equal_clicked()
{
    if(current_operation_==Operation::NO_OPERATION){
        return;
    }else{
        double num1=calculator_.GetNumber();
        double num2 = active_number_;
        QString formula = QString::number(num1) + " " + OpToString(current_operation_)+ " " +QString::number(num2) + " =";
        ui->l_formula->setText(formula);
        switch (current_operation_) {
        case Operation::ADDITION:
            calculator_.Add(num2);
        break;
        case Operation::DIVISION:
            calculator_.Div(num2);
            break;
        case Operation::MULTIPLICATION:
            calculator_.Mul(num2);
            break;
        case Operation::POWER:
            calculator_.Pow(num2);
            break;
        case Operation::SUBTRACTION:
            calculator_.Sub(num2);
            break;
        default:
            break;
        }
        double result = calculator_.GetNumber();
        active_number_=result;
        ui->l_result->setText(QString::number(result));
        input_number_="";
        current_operation_=Operation::NO_OPERATION;
    }

}


void MainWindow::on_tb_reset_clicked()
{
    current_operation_=Operation::NO_OPERATION;
    ui->l_formula->setText("");
    SetText("0");
}


void MainWindow::on_tb_add_clicked()
{
    SetOperation(Operation::ADDITION);
}


void MainWindow::on_tb_substract_clicked()
{
    SetOperation(Operation::SUBTRACTION);
}


void MainWindow::on_tb_multiplicate_clicked()
{
    SetOperation(Operation::MULTIPLICATION);
}


void MainWindow::on_tb_divide_clicked()
{
    SetOperation(Operation::DIVISION);
}


void MainWindow::on_tb_power_clicked()
{
    SetOperation(Operation::POWER);
}


void MainWindow::on_tb_ms_clicked()
{
    num_memory=active_number_;//сохраняем число в память
    save_or_not=true;
    ui->l_memory->setText("M");
}


void MainWindow::on_tb_mc_clicked()
{
    ui->l_memory->setText("");//удаляем число из памяти
    save_or_not=false;
    num_memory=0.0;
}


void MainWindow::on_tn_mr_clicked()
{
    active_number_=num_memory;//возвращаем сохраненное число
    ui->l_result->setText(QString::number(num_memory));
    input_number_="";
}

