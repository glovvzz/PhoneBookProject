#include "dialogaddedit.h"
#include "ui_dialogaddedit.h"
#include "Validator.h"
#include <QMessageBox>

DialogAddEdit::DialogAddEdit(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogAddEdit)
{
    ui->setupUi(this);
    setWindowTitle("Добавить контакт");
}







DialogAddEdit::~DialogAddEdit()
{
    delete ui;
}








Contact DialogAddEdit::getContact() const {
    Contact c;
    c.firstName = ui->editFirstName->text();
    c.lastName = ui->editLastName->text();
    c.patronymic = ui->editPatronymic->text();
    c.address = ui->editAddress->text();
    c.birthDate = ui->editBirthDate->text();
    c.email = ui->editEmail->text();


    QString phoneStr = ui->editPhone->text();
    if (!phoneStr.isEmpty()) {
        PhoneNumber pn;
        pn.type = "моб";
        pn.number = phoneStr;
        c.phones.append(pn);
    }
    return c;
}










void DialogAddEdit::setContact(const Contact &c) {
    ui->editFirstName->setText(c.firstName);
    ui->editLastName->setText(c.lastName);
    ui->editPatronymic->setText(c.patronymic);
    ui->editAddress->setText(c.address);
    ui->editBirthDate->setText(c.birthDate);
    ui->editEmail->setText(c.email);


    if (!c.phones.isEmpty()) {
        ui->editPhone->setText(c.phones[0].number);
    }
}











void DialogAddEdit::on_btnSave_clicked()
{

    QString err;

    if (!Validator::isValidName(ui->editLastName->text()))
        err += "Ошибка в Фамилии (только буквы)\n";

    if (!Validator::isValidName(ui->editFirstName->text()))
        err += "Ошибка в Имени\n";

    if (!Validator::isValidDate(ui->editBirthDate->text()))
        err += "Неверная дата (формат ДД.ММ.ГГГГ)\n";

    if (!Validator::isValidEmail(ui->editEmail->text()))
        err += "Неверный Email\n";

    if (!Validator::isValidPhone(ui->editPhone->text()))
        err += "Неверный телефон\n";


    if (!err.isEmpty()) {
        QMessageBox::warning(this, "Ошибка ввода", err);
        return;
    }


    accept();
}










void DialogAddEdit::on_btnCancel_clicked()
{
    reject();
}
