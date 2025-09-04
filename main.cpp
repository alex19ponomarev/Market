#include <QApplication>
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QString>

class StoreApp : public QWidget {
    Q_OBJECT

public:
    StoreApp(QWidget *parent = nullptr) : QWidget(parent), totalSum(0.0) {

        table = new QTableWidget(0, 3, this);
        table->setHorizontalHeaderLabels({"Название", "Цена", "Количество"});


        nameEdit = new QLineEdit(this);
        priceEdit = new QLineEdit(this);
        quantityEdit = new QLineEdit(this);

        QPushButton *addProductBtn = new QPushButton("Добавить товар", this);
        connect(addProductBtn, &QPushButton::clicked, this, &StoreApp::addProduct);


        sellNameEdit = new QLineEdit(this);
        sellQuantityEdit = new QLineEdit(this);
        QPushButton *sellBtn = new QPushButton("Продать", this);
        connect(sellBtn, &QPushButton::clicked, this, &StoreApp::sellProduct);


        sumLabel = new QLabel("Сумма в кассе: 0", this);
        totalSum = 0.0;


        QVBoxLayout *mainLayout = new QVBoxLayout;


        QHBoxLayout *addLayout = new QHBoxLayout;
        addLayout->addWidget(new QLabel("Название:"));
        addLayout->addWidget(nameEdit);
        addLayout->addWidget(new QLabel("Цена:"));
        addLayout->addWidget(priceEdit);
        addLayout->addWidget(new QLabel("Кол-во:"));
        addLayout->addWidget(quantityEdit);
        addLayout->addWidget(addProductBtn);


        QHBoxLayout *sellLayout = new QHBoxLayout;
        sellLayout->addWidget(new QLabel("Название:"));
        sellLayout->addWidget(sellNameEdit);
        sellLayout->addWidget(new QLabel("Кол-во:"));
        sellLayout->addWidget(sellQuantityEdit);
        sellLayout->addWidget(sellBtn);

        mainLayout->addLayout(addLayout);
        mainLayout->addWidget(table);
        mainLayout->addLayout(sellLayout);
        mainLayout->addWidget(sumLabel);

        setLayout(mainLayout);
        setWindowTitle("Магазин");
        resize(700, 400);
    }

private slots:
    void addProduct() {
        QString name = nameEdit->text();
        double price = priceEdit->text().toDouble();
        int quantity = quantityEdit->text().toInt();

        if (name.isEmpty() || price <= 0 || quantity <= 0) {

            return;
        }

        int row = table->rowCount();
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(name));
        table->setItem(row, 1, new QTableWidgetItem(QString::number(price)));
        table->setItem(row, 2, new QTableWidgetItem(QString::number(quantity)));


        nameEdit->clear();
        priceEdit->clear();
        quantityEdit->clear();
    }

    void sellProduct() {
        QString name = sellNameEdit->text();
        int sellQty = sellQuantityEdit->text().toInt();

        if (name.isEmpty() || sellQty <= 0) {
            return;
        }


        bool found = false;
        for (int i = 0; i < table->rowCount(); ++i) {
            if (table->item(i, 0)->text() == name) {
                int currentQty = table->item(i, 2)->text().toInt();
                double price = table->item(i, 1)->text().toDouble();

                if (currentQty >= sellQty) {

                    int newQty = currentQty - sellQty;
                    table->setItem(i, 2, new QTableWidgetItem(QString::number(newQty)));


                    totalSum += price * sellQty;
                    sumLabel->setText("Сумма в кассе: " + QString::number(totalSum));

                    found = true;
                } else {

                }
                break;
            }
        }

        if (!found) {

        }

        // Очистка полей
        sellNameEdit->clear();
        sellQuantityEdit->clear();
    }

private:
    QTableWidget *table;
    QLineEdit *nameEdit, *priceEdit, *quantityEdit;
    QLineEdit *sellNameEdit, *sellQuantityEdit;
    QLabel *sumLabel;
    double totalSum;
};

#include "main.moc"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    StoreApp store;
    store.show();
    return app.exec();
}
