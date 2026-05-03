#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QString>
#include <QVector>

class Calculator : public QWidget
{
    Q_OBJECT

public:
    Calculator(QWidget *parent = nullptr);
    ~Calculator();

private slots:
    void onNumberClicked();
    void onOperatorClicked();
    void onDecimalClicked();
    void onClearClicked();
    void onBackspaceClicked();
    void onEqualClicked();

private:
    void setupUI();
    void applyStyle();
    double calculateExpression(const QString &expression);
    bool isValidExpression(const QString &expression);
    QString formatResult(double result);
    int getPrecedence(QChar op);
    double applyOperator(double left, QChar op, double right);
    QVector<QString> tokenize(const QString &expression);
    QVector<QString> infixToPostfix(const QVector<QString> &tokens);
    double evaluatePostfix(const QVector<QString> &postfix);

    QLineEdit *display;
    QPushButton *buttons[16];
    QGridLayout *layout;
    QString currentExpression;
    bool lastResult;
};

#endif // CALCULATOR_H
