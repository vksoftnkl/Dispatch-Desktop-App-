#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlQueryModel>

class EmpParameters
{
public:
    int emp_id;
    QPixmap pixmap;
};

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_lEScanCode_returnPressed();

    void clearData();

private:
    Ui::MainWindow *ui;
    int voucher_no = 0;
    int pkd_employee = 0;
    int del_employee = 0;
    bool small_unit = false;
    bool sal_order = false;
    QList <EmpParameters> emp_list;
};
#endif // MAINWINDOW_H
