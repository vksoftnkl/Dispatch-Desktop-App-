#include "msgdialog.h"
#include "ui_msgdialog.h"

#include <QTimer>
#include "qtrpt.h"

MsgDialog::MsgDialog(QWidget *parent, QString text) :
    QDialog(parent, Qt::FramelessWindowHint),
    ui(new Ui::MsgDialog)
{
    ui->setupUi(this);
    ui->lineEdit->setText(text);

    QTimer *timer = new QTimer();
    timer->start(4000);
    connect(timer, SIGNAL(timeout()), this, SLOT(close()));

//    QtRPT *report = new QtRPT(this);

}

MsgDialog::~MsgDialog()
{
    delete ui;
}
