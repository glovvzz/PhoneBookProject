#ifndef DIALOGADDEDIT_H
#define DIALOGADDEDIT_H

#include <QDialog>
#include "Contact.h"



namespace Ui {
class DialogAddEdit;
}







class DialogAddEdit : public QDialog
{
    Q_OBJECT

public:
    explicit DialogAddEdit(QWidget *parent = nullptr);
    ~DialogAddEdit();

    Contact getContact() const;


    void setContact(const Contact& c);

private slots:
    void on_btnSave_clicked();
    void on_btnCancel_clicked();

private:
    Ui::DialogAddEdit *ui;
};

#endif
