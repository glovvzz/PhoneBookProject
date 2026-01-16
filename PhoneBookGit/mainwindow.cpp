#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "dialogaddedit.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)

    ,book("phonebook_db", true)


    //, book("data.txt", false)
{
    ui->setupUi(this);
    setWindowTitle("Телефонная книга - курсач (by MALTSEV DMITRIY)");

    ui->tableContacts->setColumnCount(3);
    ui->tableContacts->setHorizontalHeaderLabels({"Фамилия", "Имя", "Телефоны"});
    ui->tableContacts->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableContacts->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableContacts->setSelectionBehavior(QAbstractItemView::SelectRows);

    updateTable();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateTable() {
    ui->tableContacts->setRowCount(0);
    QString query = ui->editSearch->text();
    QList<int> indices = book.search(query);

    for (int index : indices) {
        Contact c = book.get(index);
        int row = ui->tableContacts->rowCount();
        ui->tableContacts->insertRow(row);

        ui->tableContacts->setItem(row, 0, new QTableWidgetItem(c.lastName));
        ui->tableContacts->setItem(row, 1, new QTableWidgetItem(c.firstName));

        QString phonesStr;
        for(const auto& p : c.phones) phonesStr += p.number + " ";
        ui->tableContacts->setItem(row, 2, new QTableWidgetItem(phonesStr));


        ui->tableContacts->item(row, 0)->setData(Qt::UserRole, index);
    }
}

void MainWindow::on_editSearch_textChanged(const QString &arg1)
{
    updateTable();
}


void MainWindow::on_btnAdd_clicked() {
    DialogAddEdit dlg(this);

    if (dlg.exec() == QDialog::Accepted) {
        Contact newC = dlg.getContact();
        book.add(newC);
        updateTable();
    }
}


void MainWindow::on_btnEdit_clicked() {
    int row = ui->tableContacts->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите контакт для редактирования!");
        return;
    }

    int id = ui->tableContacts->item(row, 0)->data(Qt::UserRole).toInt();
    Contact oldC = book.get(id);

    DialogAddEdit dlg(this);
    dlg.setContact(oldC);

    if (dlg.exec() == QDialog::Accepted) {
        Contact newC = dlg.getContact();
        book.edit(id, newC);
        updateTable();
    }
}


void MainWindow::on_btnDelete_clicked() {
    int row = ui->tableContacts->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите контакт для удаления!");
        return;
    }

    int id = ui->tableContacts->item(row, 0)->data(Qt::UserRole).toInt();


    if (QMessageBox::question(this, "Удаление", "Точно удалить?") == QMessageBox::Yes) {
        book.remove(id);
        updateTable();
    }
}
