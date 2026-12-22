#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QRegularExpression>
#include <QStack>
#include <QVector>
#include <QMap>
#include <cmath>

namespace {

struct Token
{
    QString text;
    bool isOperand = false;
};

int precedence(const QString &op)
{
    if (op == "^")  return 4;
    if (op == "u-") return 3;
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}

bool isRightAssociative(const QString &op)
{
    return op == "^" || op == "u-";
}

bool isOperator(const QString &s)
{
    return s == "+" || s == "-" || s == "*" || s == "/" ||
           s == "^" || s == "u-";
}

QVector<Token> tokenize(const QString &expression)
{
    QVector<Token> tokens;
    int i = 0;

    while (i < expression.size()) {
        const QChar ch = expression[i];

        if (ch.isSpace()) {
            ++i;
            continue;
        }

        // Числа: 12, 12.5, .5, 1.2e-3
        if (ch.isDigit() || ch == '.') {
            int start = i;
            bool hasDigit = false;

            while (i < expression.size() &&
                   (expression[i].isDigit() || expression[i] == '.')) {
                if (expression[i].isDigit())
                    hasDigit = true;
                ++i;
            }

            if (!hasDigit)
                throw QString("Некорректное число.");

            if (i < expression.size() &&
                (expression[i] == 'e' || expression[i] == 'E')) {
                ++i;
                if (i < expression.size() &&
                    (expression[i] == '+' || expression[i] == '-'))
                    ++i;

                int exponentStart = i;
                while (i < expression.size() && expression[i].isDigit())
                    ++i;

                if (exponentStart == i)
                    throw QString("Некорректная запись экспоненты.");
            }

            QString number = expression.mid(start, i - start);
            bool ok = false;
            number.toDouble(&ok);
            if (!ok)
                throw QString("Некорректное число: ") + number;

            tokens.push_back({number, true});
            continue;
        }

        // Имена переменных: латинские буквы, цифры и подчёркивание.
        if (ch.isLetter() || ch == '_') {
            int start = i++;
            while (i < expression.size() &&
                   (expression[i].isLetterOrNumber() || expression[i] == '_'))
                ++i;

            tokens.push_back({expression.mid(start, i - start), true});
            continue;
        }

        if (QString("+-*/^()").contains(ch)) {
            tokens.push_back({QString(ch), false});
            ++i;
            continue;
        }

        throw QString("Недопустимый символ: ") + ch;
    }

    if (tokens.isEmpty())
        throw QString("Введите арифметическое выражение.");

    return tokens;
}

QStringList convertToRpn(const QVector<Token> &tokens,
                         QStringList &operandOrder)
{
    QStringList output;
    QStack<QString> operators;
    bool expectOperand = true;

    for (const Token &token : tokens) {
        const QString value = token.text;

        if (token.isOperand) {
            if (!expectOperand)
                throw QString("Между операндами отсутствует оператор.");

            output << value;
            if (!operandOrder.contains(value))
                operandOrder << value;

            expectOperand = false;
            continue;
        }

        if (value == "(") {
            if (!expectOperand)
                throw QString("Перед открывающей скобкой отсутствует оператор.");

            operators.push(value);
            expectOperand = true;
            continue;
        }

        if (value == ")") {
            if (expectOperand)
                throw QString("Пустые скобки или отсутствует операнд.");

            bool foundLeftParenthesis = false;
            while (!operators.isEmpty()) {
                QString top = operators.pop();
                if (top == "(") {
                    foundLeftParenthesis = true;
                    break;
                }
                output << top;
            }

            if (!foundLeftParenthesis)
                throw QString("Несогласованные скобки.");

            expectOperand = false;
            continue;
        }

        QString op = value;

        // Унарный минус, например: -a, 2 * (-x) или 2 ^ (-3).
        if (expectOperand) {
            if (op == "-") {
                operators.push("u-");
                continue;
            }
            else if (op == "+") {
                continue;
            }
            else {
                throw QString("Оператор ") + op +
                    QString(" не может стоять в этой позиции.");
            }
        }

        while (!operators.isEmpty() && operators.top() != "(") {
            const QString top = operators.top();
            const bool shouldPop =
                isRightAssociative(op)
                    ? precedence(op) < precedence(top)
                    : precedence(op) <= precedence(top);

            if (!shouldPop)
                break;

            output << operators.pop();
        }

        operators.push(op);
        expectOperand = true;
    }

    if (expectOperand)
        throw QString("Выражение не завершено: отсутствует операнд.");

    while (!operators.isEmpty()) {
        QString op = operators.pop();
        if (op == "(")
            throw QString("Несогласованные скобки.");
        output << op;
    }

    return output;
}

double evaluateRpn(const QStringList &rpn, const QMap<QString, double> &values)
{
    QStack<double> stack;

    for (const QString &token : rpn) {
        if (token == "u-") {
            if (stack.size() < 1)
                throw QString("Ошибка вычисления унарного минуса.");
            stack.push(-stack.pop());
            continue;
        }

        if (!isOperator(token)) {
            if (!values.contains(token))
                throw QString("Не найдено значение операнда: ") + token;
            stack.push(values.value(token));
            continue;
        }

        if (stack.size() < 2)
            throw QString("Недостаточно операндов для операции ") + token;

        const double right = stack.pop();
        const double left = stack.pop();

        if (token == "+")
            stack.push(left + right);
        else if (token == "-")
            stack.push(left - right);
        else if (token == "*")
            stack.push(left * right);
        else if (token == "/") {
            if (right == 0.0)
                throw QString("Деление на ноль.");
            stack.push(left / right);
        }
        else if (token == "^")
            stack.push(std::pow(left, right));
    }

    if (stack.size() != 1)
        throw QString("Некорректное арифметическое выражение.");

    const double result = stack.pop();
    if (!std::isfinite(result))
        throw QString("Результат не является конечным числом.");

    return result;
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->polizLabel->hide();
    ui->polizEdit->hide();
    ui->variablesTable->hide();
    ui->runButton->hide();

    connect(ui->okButton, &QPushButton::clicked,
            this, &MainWindow::onOkClicked);
    connect(ui->runButton, &QPushButton::clicked,
            this, &MainWindow::onRunClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::clearOutput()
{
    poliz.clear();
    operands.clear();

    ui->polizEdit->clear();
    ui->polizLabel->hide();
    ui->polizEdit->hide();
    ui->variablesTable->hide();
    ui->runButton->hide();
    ui->variablesTable->setRowCount(0);
}

void MainWindow::onOkClicked()
{
    clearOutput();

    try {
        const QVector<Token> tokens = tokenize(ui->expressionEdit->text());
        poliz = convertToRpn(tokens, operands);

        ui->polizEdit->setText(poliz.join(" "));
        ui->polizLabel->show();
        ui->polizEdit->show();

        ui->variablesTable->setColumnCount(2);
        ui->variablesTable->setHorizontalHeaderLabels(
            QStringList() << "Name" << "Value");
        ui->variablesTable->setRowCount(operands.size());

        for (int row = 0; row < operands.size(); ++row) {
            const QString name = operands[row];

            auto *nameItem = new QTableWidgetItem(name);
            nameItem->setFlags(nameItem->flags() & ~Qt::ItemIsEditable);

            bool isNumber = false;
            const double number = name.toDouble(&isNumber);

            auto *valueItem = new QTableWidgetItem(
                isNumber ? QString::number(number, 'g', 15) : "0");

            ui->variablesTable->setItem(row, 0, nameItem);
            ui->variablesTable->setItem(row, 1, valueItem);
        }

        ui->variablesTable->horizontalHeader()->setSectionResizeMode(
            QHeaderView::Stretch);
        ui->variablesTable->verticalHeader()->setSectionResizeMode(
            QHeaderView::ResizeToContents);

        ui->variablesTable->show();
        ui->runButton->show();
    }
    catch (const QString &error) {
        QMessageBox::warning(this, "Ошибка", error);
    }
}

void MainWindow::onRunClicked()
{
    try {
        QMap<QString, double> values;

        for (int row = 0; row < ui->variablesTable->rowCount(); ++row) {
            const QString name = ui->variablesTable->item(row, 0)->text();
            const QString valueText = ui->variablesTable->item(row, 1)->text();

            bool ok = false;
            const double value = valueText.toDouble(&ok);

            if (!ok)
                throw QString("Некорректное значение для ") + name;

            values.insert(name, value);
        }

        const double result = evaluateRpn(poliz, values);

        QMessageBox::information(
            this,
            "Result",
            "Результат: " + QString::number(result, 'g', 15));
    }
    catch (const QString &error) {
        QMessageBox::warning(this, "Ошибка вычисления", error);
    }
}
