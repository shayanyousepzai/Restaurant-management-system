#include "mainwindow.h"

#include <QAbstractItemView>
#include <QFont>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QGridLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPalette>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), subtotalLabel(0), gstLabel(0), totalLabel(0), cartTable(0)
{
    foodNames[0] = "Burger";       foodPrices[0] = 120;
    foodNames[1] = "Pizza";        foodPrices[1] = 250;
    foodNames[2] = "Sandwich";     foodPrices[2] = 100;
    foodNames[3] = "French Fries"; foodPrices[3] = 90;
    foodNames[4] = "Cold Coffee";  foodPrices[4] = 110;

    for (int i = 0; i < 5; ++i)
        quantities[i] = 0;

    setWindowTitle("Restaurant Management System");
    resize(1120, 720);
    createInterface();
}

QString MainWindow::rupees(int amount) const
{
    return QString::fromUtf8("₹") + QString::number(amount);
}

void MainWindow::createInterface()
{
    QWidget *central = new QWidget(this);
    central->setStyleSheet("QWidget { background: #f5f3ef; color: #302c27; }"
                           "QPushButton { background: #b76532; color: white; border: 0;"
                           " border-radius: 8px; padding: 10px 14px; font-weight: 600; }"
                           "QPushButton:hover { background: #98502a; }"
                           "QPushButton#quiet { background: #eee7df; color: #513d2f; }"
                           "QPushButton#quiet:hover { background: #e1d5c9; }"
                           "QLabel#muted { color: #847c73; }"
                           "QTableWidget { background: white; border: 1px solid #e8e1d9;"
                           " border-radius: 8px; gridline-color: #eee9e3; }"
                           "QHeaderView::section { background: #f7f3ee; padding: 7px; border: 0; }"
                           "QPushButton#nav { background: transparent; color: #eee7df;"
                           " text-align: left; padding: 12px; }"
                           "QPushButton#nav:hover { background: #604632; }"
                           "QPushButton#addToCart, QPushButton#mainBill { background-color: #b76532; color: #302c27;"
                           " border: 0; border-radius: 8px; padding: 10px 14px; font-weight: 600; }"
                           "QPushButton#addToCart:hover, QPushButton#mainBill:hover { background-color: #98502a; }");

    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Sidebar: simple navigation and restaurant name.
    QWidget *sidebar = new QWidget;
    sidebar->setFixedWidth(205);
    sidebar->setStyleSheet("background: #342a23; color: white;");
    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(16, 24, 16, 20);
    QLabel *brand = new QLabel("  ◉  THE\n      CORNER TABLE");
    brand->setStyleSheet("color: white; font-size: 17px; font-weight: 700; padding: 5px;");
    sideLayout->addWidget(brand);
    sideLayout->addSpacing(30);
    const QString navigation[] = {"Dashboard", "Food Menu", "New Order", "Billing"};
    for (int i = 0; i < 4; ++i) {
        QPushButton *navButton = new QPushButton(navigation[i]);
        navButton->setObjectName("nav");
        sideLayout->addWidget(navButton);
        if (i == 2) {
            connect(navButton, &QPushButton::clicked, this, [this]() {
                QMessageBox::information(this, "New Order", "Add dishes from the menu to start a new order.");
            });
        } else if (i == 3) {
            connect(navButton, &QPushButton::clicked, this, &MainWindow::showReceipt);
        } else {
            const QString title = navigation[i];
            connect(navButton, &QPushButton::clicked, this, [this, i, title]() {
                QMessageBox::information(this, title,
                                         i == 0 ? "Welcome to your restaurant dashboard."
                                                : "Choose a dish from the menu to add it to the order.");
            });
        }
    }
    sideLayout->addStretch();
    QPushButton *exitButton = new QPushButton("Exit");
    exitButton->setObjectName("nav");
    sideLayout->addWidget(exitButton);
    connect(exitButton, &QPushButton::clicked, this, &QWidget::close);
    mainLayout->addWidget(sidebar);

    // Center area: welcome text and five menu cards.
    QWidget *center = new QWidget;
    QVBoxLayout *centerLayout = new QVBoxLayout(center);
    centerLayout->setContentsMargins(28, 25, 20, 24);
    QLabel *heading = new QLabel("Good day!  Welcome to the restaurant");
    heading->setStyleSheet("font-size: 23px; font-weight: 700;");
    centerLayout->addWidget(heading);
    QLabel *subheading = new QLabel("Select a dish to add it to the current order.");
    subheading->setObjectName("muted");
    centerLayout->addWidget(subheading);
    centerLayout->addSpacing(18);

    QGridLayout *menuGrid = new QGridLayout;
    menuGrid->setSpacing(14);
    for (int i = 0; i < 5; ++i) {
        QWidget *card = new QWidget;
        card->setObjectName("menuCard");
        card->setMinimumSize(190, 185);
        // Set the card background without giving the card its own style sheet.
        // This lets the shared button style remain visible on its Add button.
        QPalette cardPalette = card->palette();
        cardPalette.setColor(QPalette::Window, Qt::white);
        card->setPalette(cardPalette);
        card->setAutoFillBackground(true);
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(16, 14, 16, 14);
        QLabel *icon = new QLabel(QString::fromUtf8(i == 0 ? "🍔" : i == 1 ? "🍕" : i == 2 ? "🥪" : i == 3 ? "🍟" : "☕"));
        icon->setStyleSheet("font-size: 32px; border: 0; background: transparent;");
        QLabel *name = new QLabel(foodNames[i]);
        name->setStyleSheet("font-size: 16px; font-weight: 700; border: 0; background: transparent;");
        QLabel *price = new QLabel(rupees(foodPrices[i]));
        price->setStyleSheet("font-size: 15px; color: #a85a2e; border: 0; background: transparent;");
        QPushButton *addButton = new QPushButton("Add to Cart");
        addButton->setObjectName("addToCart");
        connect(addButton, &QPushButton::clicked, this, [this, i]() { addToCart(i); });
        cardLayout->addWidget(icon);
        cardLayout->addWidget(name);
        cardLayout->addWidget(price);
        cardLayout->addStretch();
        cardLayout->addWidget(addButton);
        menuGrid->addWidget(card, i / 2, i % 2);
    }
    centerLayout->addLayout(menuGrid);
    centerLayout->addStretch();
    mainLayout->addWidget(center, 1);

    // Right panel: cart rows and order totals.
    QWidget *cartPanel = new QWidget;
    cartPanel->setFixedWidth(345);
    cartPanel->setStyleSheet("background: white; border-left: 1px solid #e9e2da;");
    QVBoxLayout *cartLayout = new QVBoxLayout(cartPanel);
    cartLayout->setContentsMargins(20, 25, 20, 22);
    QLabel *cartHeading = new QLabel("Current Order");
    cartHeading->setStyleSheet("font-size: 20px; font-weight: 700; background: transparent;");
    cartLayout->addWidget(cartHeading);
    QLabel *cartHint = new QLabel("Adjust quantities or remove a dish.");
    cartHint->setObjectName("muted");
    cartLayout->addWidget(cartHint);
    cartTable = new QTableWidget(0, 4);
    cartTable->setHorizontalHeaderLabels(QStringList() << "Item" << "Qty" << "Price" << "Remove");
    cartTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    cartTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    cartTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    cartTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    cartTable->verticalHeader()->setVisible(false);
    cartTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    cartTable->setSelectionMode(QAbstractItemView::NoSelection);
    cartTable->setMinimumHeight(250);
    cartLayout->addWidget(cartTable, 1);

    subtotalLabel = new QLabel;
    gstLabel = new QLabel;
    totalLabel = new QLabel;
    totalLabel->setStyleSheet("font-size: 19px; font-weight: 700; color: #a85a2e; background: transparent;");
    cartLayout->addWidget(subtotalLabel);
    cartLayout->addWidget(gstLabel);
    cartLayout->addWidget(totalLabel);
    QPushButton *billButton = new QPushButton("Generate Bill");
    billButton->setObjectName("mainBill");
    billButton->setMinimumHeight(44);
    cartLayout->addWidget(billButton);
    connect(billButton, &QPushButton::clicked, this, &MainWindow::showReceipt);
    mainLayout->addWidget(cartPanel);

    setCentralWidget(central);
    updateCart();
}

void MainWindow::addToCart(int foodIndex)
{
    if (foodIndex < 0 || foodIndex >= 5) {
        QMessageBox::warning(this, "Menu", "That menu item could not be selected.");
        return;
    }
    ++quantities[foodIndex];
    updateCart();
}

void MainWindow::changeQuantity(int foodIndex, int change)
{
    if (foodIndex < 0 || foodIndex >= 5 || quantities[foodIndex] <= 0)
        return;
    quantities[foodIndex] += change;
    if (quantities[foodIndex] < 0)
        quantities[foodIndex] = 0;
    updateCart();
}

void MainWindow::removeFromCart(int foodIndex)
{
    if (foodIndex < 0 || foodIndex >= 5)
        return;
    quantities[foodIndex] = 0;
    updateCart();
}

void MainWindow::updateCart()
{
    int subtotal = 0;
    int row = 0;
    cartTable->setRowCount(0);

    for (int i = 0; i < 5; ++i) {
        if (quantities[i] > 0) {
            cartTable->insertRow(row);
            cartTable->setItem(row, 0, new QTableWidgetItem(foodNames[i]));

            // Quantity controls update the simple quantities array.
            QWidget *quantityWidget = new QWidget;
            QHBoxLayout *quantityLayout = new QHBoxLayout(quantityWidget);
            quantityLayout->setContentsMargins(0, 0, 0, 0);
            QPushButton *minusButton = new QPushButton("−");
            minusButton->setObjectName("quiet");
            QPushButton *plusButton = new QPushButton("+");
            plusButton->setObjectName("quiet");
            QLabel *quantityText = new QLabel(QString::number(quantities[i]));
            quantityLayout->addWidget(minusButton);
            quantityLayout->addWidget(quantityText);
            quantityLayout->addWidget(plusButton);
            connect(minusButton, &QPushButton::clicked, this, [this, i]() { changeQuantity(i, -1); });
            connect(plusButton, &QPushButton::clicked, this, [this, i]() { changeQuantity(i, 1); });
            cartTable->setCellWidget(row, 1, quantityWidget);

            const int lineTotal = foodPrices[i] * quantities[i];
            cartTable->setItem(row, 2, new QTableWidgetItem(rupees(lineTotal)));
            QPushButton *removeButton = new QPushButton("×");
            removeButton->setObjectName("quiet");
            connect(removeButton, &QPushButton::clicked, this, [this, i]() { removeFromCart(i); });
            cartTable->setCellWidget(row, 3, removeButton);
            subtotal += lineTotal;
            ++row;
        }
    }

    const int gst = (subtotal * 5 + 50) / 100; // Round GST to the nearest rupee.
    subtotalLabel->setText("Subtotal     " + rupees(subtotal));
    gstLabel->setText("GST (5%)     " + rupees(gst));
    totalLabel->setText("Total           " + rupees(subtotal + gst));
}

void MainWindow::showReceipt()
{
    int subtotal = 0;
    bool hasItems = false;
    QString receipt = "THE CORNER TABLE\nRestaurant Order Receipt\n--------------------------------\n";

    for (int i = 0; i < 5; ++i) {
        if (quantities[i] > 0) {
            hasItems = true;
            const int lineTotal = foodPrices[i] * quantities[i];
            subtotal += lineTotal;
            receipt += foodNames[i] + "  x " + QString::number(quantities[i])
                    + "     " + rupees(lineTotal) + "\n";
        }
    }

    if (!hasItems) {
        QMessageBox::information(this, "No items yet", "Your order is empty. Add a dish before generating a bill.");
        return;
    }

    const int gst = (subtotal * 5 + 50) / 100;
    receipt += "--------------------------------\nSubtotal: " + rupees(subtotal)
            + "\nGST (5%): " + rupees(gst)
            + "\nTOTAL: " + rupees(subtotal + gst);
    QMessageBox box(this);
    box.setWindowTitle("Order Receipt");
    box.setText(receipt);
    box.setInformativeText("Confirm the order to complete the bill and clear the cart.");
    QPushButton *completeButton = box.addButton("Complete Order", QMessageBox::AcceptRole);
    box.addButton("Cancel", QMessageBox::RejectRole);
    box.exec();
    if (box.clickedButton() == completeButton) {
        for (int i = 0; i < 5; ++i)
            quantities[i] = 0;
        updateCart();
        QMessageBox::information(this, "Order complete", "Thank you! The order is complete and the cart is clear.");
    }
}




