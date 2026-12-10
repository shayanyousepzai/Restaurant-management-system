#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLabel;
class QTableWidget;
class QWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);

private:
    QString foodNames[5];
    int foodPrices[5];
    int quantities[5];

    QLabel *subtotalLabel;
    QLabel *gstLabel;
    QLabel *totalLabel;
    QTableWidget *cartTable;

    void createInterface();
    void addToCart(int foodIndex);
    void changeQuantity(int foodIndex, int change);
    void removeFromCart(int foodIndex);
    void updateCart();
    void showReceipt();
    QString rupees(int amount) const;
};

#endif // MAINWINDOW_H

