#include "calculator.h"
#include <QRegularExpression>
#include <QMessageBox>
#include <QChar>
#include <cmath>

namespace {
    const QChar CHAR_MULTIPLY = QChar(0x00D7);
    const QChar CHAR_DIVIDE = QChar(0x00F7);
    const QString STR_MULTIPLY = QString(CHAR_MULTIPLY);
    const QString STR_DIVIDE = QString(CHAR_DIVIDE);
}

Calculator::Calculator(QWidget *parent)
    : QWidget(parent)
    , lastResult(false)
{
    setupUI();
    applyStyle();
}

Calculator::~Calculator()
{
}

void Calculator::setupUI()
{
    setFixedSize(320, 420);
    setWindowTitle(tr("Calculator"));

    display = new QLineEdit("0");
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    QFont font = display->font();
    font.setPointSize(18);
    display->setFont(font);
    display->setMinimumHeight(50);

    layout = new QGridLayout(this);
    layout->setSpacing(5);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->addWidget(display, 0, 0, 1, 4);

    QString buttonTexts[] = {
        "C", STR_DIVIDE, STR_MULTIPLY, "←",
        "7", "8", "9", "-",
        "4", "5", "6", "+",
        "1", "2", "3", "="
    };

    int buttonIndex = 0;
    for (int row = 1; row < 5; ++row) {
        for (int col = 0; col < 4; ++col) {
            QPushButton *button = new QPushButton(buttonTexts[buttonIndex]);
            button->setFixedSize(60, 60);
            layout->addWidget(button, row, col);

            QString text = buttonTexts[buttonIndex];
            if (text >= "0" && text <= "9") {
                connect(button, &QPushButton::clicked, this, &Calculator::onNumberClicked);
            } else if (text == "." ) {
                connect(button, &QPushButton::clicked, this, &Calculator::onDecimalClicked);
            } else if (text == "+" || text == "-" || text == STR_MULTIPLY || text == STR_DIVIDE) {
                connect(button, &QPushButton::clicked, this, &Calculator::onOperatorClicked);
            } else if (text == "C") {
                connect(button, &QPushButton::clicked, this, &Calculator::onClearClicked);
            } else if (text == "←") {
                connect(button, &QPushButton::clicked, this, &Calculator::onBackspaceClicked);
            } else if (text == "=") {
                connect(button, &QPushButton::clicked, this, &Calculator::onEqualClicked);
            }

            buttons[buttonIndex] = button;
            buttonIndex++;
        }
    }

    QPushButton *zeroButton = new QPushButton("0");
    zeroButton->setFixedSize(125, 60);
    layout->addWidget(zeroButton, 5, 0, 1, 2);
    connect(zeroButton, &QPushButton::clicked, this, &Calculator::onNumberClicked);

    QPushButton *pointButton = new QPushButton(".");
    pointButton->setFixedSize(60, 60);
    layout->addWidget(pointButton, 5, 2);
    connect(pointButton, &QPushButton::clicked, this, &Calculator::onDecimalClicked);

    setLayout(layout);
}

void Calculator::applyStyle()
{
    QString styleSheet = QString(
        "Calculator {"
        "    background-color: #2c3e50;"
        "}"
        "QLineEdit {"
        "    background-color: #34495e;"
        "    color: #000000;"
        "    border: none;"
        "    border-radius: 5px;"
        "    padding: 5px;"
        "}"
        "QPushButton {"
        "    background-color: #34495e;"
        "    color: #ecf0f1;"
        "    border: none;"
        "    border-radius: 10px;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #5dade2;"
        "    color: #ffffff;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #3498db;"
        "    color: #ffffff;"
        "}"
        "QPushButton#operatorButton {"
        "    background-color: #e67e22;"
        "}"
        "QPushButton#operatorButton:hover {"
        "    background-color: #f39c12;"
        "}"
        "QPushButton#operatorButton:pressed {"
        "    background-color: #d35400;"
        "}"
        "QPushButton#functionButton {"
        "    background-color: #95a5a6;"
        "}"
        "QPushButton#functionButton:hover {"
        "    background-color: #bdc3c7;"
        "}"
        "QPushButton#functionButton:pressed {"
        "    background-color: #7f8c8d;"
        "}"
        "QPushButton#equalsButton {"
        "    background-color: #27ae60;"
        "}"
        "QPushButton#equalsButton:hover {"
        "    background-color: #2ecc71;"
        "}"
        "QPushButton#equalsButton:pressed {"
        "    background-color: #229954;"
        "}"
    );

    setStyleSheet(styleSheet);

    for (int i = 0; i < 16; ++i) {
        if (buttons[i]) {
            QString text = buttons[i]->text();
            if (text == "+" || text == "-" || text == STR_MULTIPLY || text == STR_DIVIDE) {
                buttons[i]->setObjectName("operatorButton");
            } else if (text == "C" || text == "←") {
                buttons[i]->setObjectName("functionButton");
            } else if (text == "=") {
                buttons[i]->setObjectName("equalsButton");
            }
        }
    }
}

void Calculator::onNumberClicked()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    if (lastResult) {
        currentExpression.clear();
        display->setText("0");
        lastResult = false;
    }

    QString number = button->text();
    QString currentText = display->text();

    if (currentText == "0" && number != "0") {
        currentExpression = number;
    } else if (currentText == "0" && number == "0") {
        return;
    } else {
        currentExpression += number;
    }

    display->setText(currentExpression);
}

void Calculator::onOperatorClicked()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    if (lastResult) {
        lastResult = false;
    }

    QString op = button->text();
    QString displayText = display->text();

    if (displayText.isEmpty() || displayText == "Error") {
        return;
    }

    QChar lastChar = displayText.back();
    if (lastChar == '+' || lastChar == '-' || lastChar == CHAR_MULTIPLY || lastChar == CHAR_DIVIDE) {
        currentExpression = displayText.left(displayText.length() - 1) + op;
    } else {
        currentExpression += op;
    }

    display->setText(currentExpression);
}

void Calculator::onDecimalClicked()
{
    if (lastResult) {
        currentExpression.clear();
        display->setText("0");
        lastResult = false;
    }

    QString displayText = display->text();

    int lastOperatorIndex = -1;
    for (int i = displayText.length() - 1; i >= 0; --i) {
        QChar c = displayText[i];
        if (c == '+' || c == '-' || c == CHAR_MULTIPLY || c == CHAR_DIVIDE) {
            lastOperatorIndex = i;
            break;
        }
    }

    QString lastNumber;
    if (lastOperatorIndex == -1) {
        lastNumber = displayText;
    } else {
        lastNumber = displayText.mid(lastOperatorIndex + 1);
    }

    if (lastNumber.contains('.')) {
        return;
    }

    if (displayText.isEmpty() || displayText.back() == '+' || displayText.back() == '-' || 
        displayText.back() == CHAR_MULTIPLY || displayText.back() == CHAR_DIVIDE) {
        currentExpression += "0.";
    } else {
        currentExpression += ".";
    }

    display->setText(currentExpression);
}

void Calculator::onClearClicked()
{
    currentExpression.clear();
    display->setText("0");
    lastResult = false;
}

void Calculator::onBackspaceClicked()
{
    if (lastResult) {
        onClearClicked();
        return;
    }

    if (currentExpression.isEmpty()) {
        return;
    }

    currentExpression.chop(1);
    if (currentExpression.isEmpty()) {
        display->setText("0");
    } else {
        display->setText(currentExpression);
    }
}

void Calculator::onEqualClicked()
{
    QString displayText = display->text();

    if (displayText.isEmpty() || displayText == "Error") {
        return;
    }

    QChar lastChar = displayText.back();
    while (lastChar == '+' || lastChar == '-' || lastChar == CHAR_MULTIPLY || lastChar == CHAR_DIVIDE) {
        displayText.chop(1);
        if (displayText.isEmpty()) {
            display->setText("0");
            return;
        }
        lastChar = displayText.back();
    }

    if (!isValidExpression(displayText)) {
        display->setText("Error");
        currentExpression = "Error";
        lastResult = true;
        return;
    }

    try {
        double result = calculateExpression(displayText);
        QString formattedResult = formatResult(result);
        display->setText(formattedResult);
        currentExpression = formattedResult;
        lastResult = true;
    } catch (const QString &error) {
        QMessageBox::warning(this, tr("Error"), error);
        display->setText("Error");
        currentExpression = "Error";
        lastResult = true;
    }
}

bool Calculator::isValidExpression(const QString &expression)
{
    if (expression.isEmpty()) return false;

    int parenthesisCount = 0;
    QChar lastChar = ' ';

    for (int i = 0; i < expression.length(); ++i) {
        QChar c = expression[i];

        if (c == '+' || c == '-' || c == CHAR_MULTIPLY || c == CHAR_DIVIDE) {
            if (i == 0 && c != '-') return false;
            if (lastChar == '+' || lastChar == '-' || lastChar == CHAR_MULTIPLY || lastChar == CHAR_DIVIDE) {
                return false;
            }
        }

        lastChar = c;
    }

    return true;
}

int Calculator::getPrecedence(QChar op)
{
    if (op == '+' || op == '-') return 1;
    if (op == CHAR_MULTIPLY || op == CHAR_DIVIDE) return 2;
    return 0;
}

double Calculator::applyOperator(double left, QChar op, double right)
{
    if (op == '+') return left + right;
    if (op == '-') return left - right;
    if (op == CHAR_MULTIPLY) return left * right;
    if (op == CHAR_DIVIDE) {
        if (right == 0.0) {
            throw QString(tr("Division by zero!"));
        }
        return left / right;
    }
    return 0.0;
}

QVector<QString> Calculator::tokenize(const QString &expression)
{
    QVector<QString> tokens;
    QString currentNumber;

    for (int i = 0; i < expression.length(); ++i) {
        QChar c = expression[i];

        if ((c >= '0' && c <= '9') || c == '.') {
            currentNumber += c;
        } else if (c == '+' || c == '-' || c == CHAR_MULTIPLY || c == CHAR_DIVIDE) {
            if (!currentNumber.isEmpty()) {
                tokens.append(currentNumber);
                currentNumber.clear();
            }

            if (c == '-' && (i == 0 || expression[i-1] == '+' || expression[i-1] == '-' || 
                           expression[i-1] == CHAR_MULTIPLY || expression[i-1] == CHAR_DIVIDE)) {
                currentNumber += c;
            } else {
                tokens.append(QString(c));
            }
        }
    }

    if (!currentNumber.isEmpty()) {
        tokens.append(currentNumber);
    }

    return tokens;
}

QVector<QString> Calculator::infixToPostfix(const QVector<QString> &tokens)
{
    QVector<QString> postfix;
    QVector<QString> operatorStack;

    for (const QString &token : tokens) {
        if (token.length() == 1) {
            QChar c = token[0];
            if (c == '+' || c == '-' || c == CHAR_MULTIPLY || c == CHAR_DIVIDE) {
                while (!operatorStack.isEmpty()) {
                    QString topOp = operatorStack.back();
                    if (getPrecedence(topOp[0]) >= getPrecedence(c)) {
                        postfix.append(topOp);
                        operatorStack.pop_back();
                    } else {
                        break;
                    }
                }
                operatorStack.append(token);
            } else {
                postfix.append(token);
            }
        } else {
            postfix.append(token);
        }
    }

    while (!operatorStack.isEmpty()) {
        postfix.append(operatorStack.back());
        operatorStack.pop_back();
    }

    return postfix;
}

double Calculator::evaluatePostfix(const QVector<QString> &postfix)
{
    QVector<double> operandStack;

    for (const QString &token : postfix) {
        if (token.length() == 1) {
            QChar c = token[0];
            if (c == '+' || c == '-' || c == CHAR_MULTIPLY || c == CHAR_DIVIDE) {
                if (operandStack.size() < 2) {
                    throw QString(tr("Invalid expression!"));
                }
                double right = operandStack.back();
                operandStack.pop_back();
                double left = operandStack.back();
                operandStack.pop_back();
                double result = applyOperator(left, c, right);
                operandStack.append(result);
            } else {
                operandStack.append(token.toDouble());
            }
        } else {
            operandStack.append(token.toDouble());
        }
    }

    if (operandStack.size() != 1) {
        throw QString(tr("Invalid expression!"));
    }

    return operandStack.back();
}

double Calculator::calculateExpression(const QString &expression)
{
    QVector<QString> tokens = tokenize(expression);
    QVector<QString> postfix = infixToPostfix(tokens);
    return evaluatePostfix(postfix);
}

QString Calculator::formatResult(double result)
{
    if (std::isnan(result) || std::isinf(result)) {
        return "Error";
    }

    const double MAX_DISPLAY_VALUE = 1e15;
    const double MIN_DISPLAY_VALUE = 1e-10;

    double absResult = std::abs(result);
    
    if (absResult >= MAX_DISPLAY_VALUE || (absResult < MIN_DISPLAY_VALUE && absResult > 0)) {
        return QString::number(result, 'g', 10);
    }

    QString resultStr;
    if (std::floor(result) == result) {
        if (absResult <= 9e18) {
            resultStr = QString::number(static_cast<long long>(result));
        } else {
            resultStr = QString::number(result, 'g', 15);
        }
    } else {
        resultStr = QString::number(result, 'g', 15);
    }

    if (resultStr.length() > 15) {
        return QString::number(result, 'g', 10);
    }

    return resultStr;
}
