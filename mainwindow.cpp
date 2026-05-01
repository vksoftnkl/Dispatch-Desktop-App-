#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "msgdialog.h"

#include <QSettings>
#include <QSqlDatabase>
#include <QDesktopWidget>
#include <QDebug>
#include <QSqlQuery>
#include <QDateTime>
#include <QSqlError>
#include <QMessageBox>
#include <QSqlQueryModel>
#include <QShortcut>
#include <QTimer>
#include <QElapsedTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->centralWidget()->setLayout(ui->GLMainLayout);
    ui->tableEmp->horizontalHeader()->show();
    qApp->processEvents();

    QSettings *settings = new QSettings(QCoreApplication::applicationDirPath().append("/AppConfig.ini"), QSettings::IniFormat);
    QSqlDatabase posDB = QSqlDatabase::addDatabase("QPSQL");
    posDB.setHostName(settings->value("/DBConnection/HostName").toString());
    posDB.setDatabaseName(settings->value("/DBConnection/DBName").toString());
    posDB.setPort(settings->value("/DBConnection/PortNo").toInt());
    posDB.setUserName(settings->value("/DBConnection/DBUser").toString());
    posDB.setPassword(settings->value("/DBConnection/DBPassword").toString());
    if (!posDB.open())
        QMessageBox::warning(this, "DB Error", posDB.lastError().text());

    ui->lblPackedEmpImage->setFixedSize(settings->value("/UIDetails/EmpImageWidth").toInt(), settings->value("/UIDetails/EmpImageWidth").toInt());
    ui->lblDelEmpImage->setFixedSize(settings->value("/UIDetails/EmpImageWidth").toInt(), settings->value("/UIDetails/EmpImageWidth").toInt());

    ui->tableEmp->setColumnHidden(0, true);
    ui->tableEmp->setFixedWidth(settings->value("/UIDetails/EmpTableWidth").toInt());
    ui->tableEmp->verticalHeader()->setDefaultSectionSize(settings->value("/UIDetails/EmpTableRowHeight").toInt()+10);
    qApp->processEvents();
    int table_width = ui->tableEmp->width();
    ui->tableEmp->setColumnWidth(1, (table_width*60)/100);
    ui->tableEmp->setColumnWidth(2, (table_width*20)/100);
    ui->tableEmp->setColumnWidth(3, (table_width*20)/100);
    int row = 0;

    QString append_string = settings->value("/DBQuery/EmpList").toString();

    QSqlQuery dbreader("SELECT EMP.emp_id, EMP.emp_name, EMP.emp_photo, PACK.packed_count, DEL.del_count"
                       " FROM employee_master EMP"
                           " LEFT JOIN LATERAL (SELECT packed_by[1] AS packed_by, COUNT(*) AS packed_count FROM sales WHERE status = true AND del_date::date = current_date GROUP BY packed_by) PACK ON PACK.packed_by = EMP.emp_id"
                           " LEFT JOIN LATERAL (SELECT supervisor_id[1] AS supervisor_id, COUNT(*) AS del_count FROM sales WHERE status = true AND del_date::date = current_date GROUP BY supervisor_id) DEL ON DEL.supervisor_id = EMP.emp_id"
                       " WHERE EMP.status = true AND EMP.active_status = true "+(append_string.isEmpty() ? "" : append_string)+""); // AND EMP.designation_id = 5
    while (dbreader.next()) {
        QPixmap pixmap;
        pixmap.loadFromData( QByteArray::fromBase64( dbreader.value("emp_photo").toByteArray() ) );

        EmpParameters param;
        param.emp_id = dbreader.value("emp_id").toInt();
        param.pixmap = pixmap;
        emp_list << param;

        row = ui->tableEmp->rowCount();
        ui->tableEmp->insertRow(row);

        QTableWidgetItem *item_empid = new QTableWidgetItem;
        item_empid->setText(dbreader.value("emp_id").toString());
        ui->tableEmp->setItem(row, 0, item_empid);

        QTableWidgetItem *item = new QTableWidgetItem;
        item->setData(Qt::DecorationRole, pixmap.scaled(settings->value("/UIDetails/EmpTableRowHeight").toInt(), settings->value("/UIDetails/EmpTableRowHeight").toInt(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        item->setText(dbreader.value("emp_name").toString());
        ui->tableEmp->setItem(row, 1, item);

        QTableWidgetItem *item1 = new QTableWidgetItem;
        item1->setForeground(Qt::yellow);
        item1->setText(dbreader.value("packed_count").toString());
        item1->setTextAlignment(Qt::AlignCenter);
        ui->tableEmp->setItem(row, 2, item1);

        QTableWidgetItem *item2 = new QTableWidgetItem;
        item2->setForeground(Qt::yellow);
        item2->setText(dbreader.value("del_count").toString());
        item2->setTextAlignment(Qt::AlignCenter);
        ui->tableEmp->setItem(row, 3, item2);
    }

//    EmpParameters param = emp_list.at(0);
//    ui->lblPackedEmpImage->setPixmap(param.pixmap);
//    ui->lblPackedEmpImage->setScaledContents(true);
//    ui->lblDelEmpImage->setPixmap(param.pixmap);
//    ui->lblDelEmpImage->setScaledContents(true);

    /*ui->tableBills->verticalHeader()->setDefaultSectionSize(settings->value("/UIDetails/TableRowHeight").toInt());
    qApp->processEvents();
    table_width = ui->tableBills->width();
    model = new QSqlQueryModel;
    model->setQuery("SELECT to_char(SAL.sale_date, 'dd/MM hh:mm AM'), SAL.bill_refno, CUST.cust_tname, CUST.cust_tadd2, CUST.cust_phone1 FROM sales SAL INNER JOIN customers CUST ON CUST.cust_id = SAL.sale_cust_id WHERE SAL.status = true AND SAL.del_taken = false ORDER BY SAL.sale_date");
    model->setHeaderData(0, Qt::Horizontal, "Date");
    model->setHeaderData(1, Qt::Horizontal, "Bill No");
    model->setHeaderData(2, Qt::Horizontal, "Customer");
    model->setHeaderData(3, Qt::Horizontal, "Place");
    model->setHeaderData(4, Qt::Horizontal, "Mobile No");
    ui->tableBills->setModel(model);
    ui->tableBills->setColumnWidth(0, (table_width*15)/100);
    ui->tableBills->setColumnWidth(1, (table_width*15)/100);
    ui->tableBills->setColumnWidth(2, (table_width*30)/100);
    ui->tableBills->setColumnWidth(3, (table_width*20)/100);
    ui->tableBills->setColumnWidth(4, (table_width*10)/100);

    QTimer *timer = new QTimer(this);
    timer->start(120000);
    connect(timer, &QTimer::timeout, [this] {
        model->setQuery(model->query().lastQuery());
        ui->tableBills->update();
    });   */

    //
    ui->tableEmp->sortByColumn(2, Qt::DescendingOrder);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_lEScanCode_returnPressed()
{
    if (ui->lEScanCode->text() == "CLEAR") {
        ui->lEScanCode->clear();
        this->clearData();
    }
    else if (ui->lEScanCode->text().left(3) == "PKD") {
        if (pkd_employee != 0) {
            ui->lEScanCode->clear();
            return;
        }
        for (int i = 0; i < emp_list.count(); ++i) {
            EmpParameters param = emp_list.at(i);
            if (param.emp_id == ui->lEScanCode->text().remove(0, 3).toInt()) {
                i = emp_list.count();
                pkd_employee = ui->lEScanCode->text().remove(0, 3).toInt();
                ui->lblPackedEmpImage->setPixmap(param.pixmap);
                ui->lblPackedEmpImage->setScaledContents( true );
            }
        }
        ui->lEScanCode->clear();
    }
    else if (ui->lEScanCode->text().left(3) == "DEL") {
        if (sal_order == false) {
            for (int i = 0; i < emp_list.count(); ++i) {
                EmpParameters param = emp_list.at(i);
                if (param.emp_id == ui->lEScanCode->text().remove(0, 3).toInt()) {
                    i = emp_list.count();
                    del_employee = ui->lEScanCode->text().remove(0, 3).toInt();
                    ui->lblDelEmpImage->setPixmap(param.pixmap);
                    ui->lblDelEmpImage->setScaledContents( true );
                }
            }
        }
        ui->lEScanCode->clear();
    }
    else if (ui->lEScanCode->text() == "SAVE") {
        ui->lEScanCode->clear();
        if (voucher_no == 0) {
            MsgDialog *msgFrame = new MsgDialog(this, "பில் எண்ணை உள்ளீடு செய்யவும்");
            msgFrame->show();
            return;
        }
        if (pkd_employee == 0 && del_employee == 0) {
            MsgDialog *msgFrame = new MsgDialog(this, "பணியாளர் எண்ணை உள்ளீடு செய்யவும்");
            msgFrame->show();
            return;
        }
        if (del_employee != 0 && (pkd_employee == 0 && small_unit == true)) {
            MsgDialog *msgFrame = new MsgDialog(this, "பேக்கிங் செய்த பணியாளர் எண்ணை உள்ளீடு செய்யவும்");
            msgFrame->show();
            return;
        }

        if (sal_order == true) {
            QSqlQuery dbreader ("UPDATE sales_orders SET packed_by = '{"+QString::number(pkd_employee)+"}' WHERE voucher_no = "+QString::number(voucher_no)+"");
            if (dbreader.lastError().isValid()) {
                QMessageBox::information(this, "DB Error", dbreader.lastError().text());
                return;
            } else {
                MsgDialog *msgFrame = new MsgDialog(this, "Saved Successfully");
                msgFrame->show();

                for (int row = 0; row < ui->tableEmp->rowCount(); ++row) {
                    if (ui->tableEmp->item(row, 0)->text().toInt() == pkd_employee) {
                        QTableWidgetItem *item = new QTableWidgetItem(QString::number(ui->tableEmp->item(row, 2)->text().toInt()+1));
                        item->setTextAlignment(Qt::AlignCenter);
                        item->setForeground(Qt::yellow);
                        ui->tableEmp->setItem(row, 2, item);
                    }
                }
            }
        }
        else {
            QString delivery = (del_employee != 0) ? "true" : "false";
            QString emp_pack = (pkd_employee == 0) ? "null" : "'{"+QString::number(pkd_employee)+"}'";
            QString emp_del = (del_employee == 0) ? "null" : "'{"+QString::number(del_employee)+"}'";

            QSqlQuery dbreader ("UPDATE sales SET bill_del = '"+QString(delivery)+"', del_taken = '"+QString(delivery)+"', del_date = NOW(), packed_by = "+emp_pack+", supervisor_id = "+emp_del+" WHERE voucher_no = "+QString::number(voucher_no)+"");
            if (dbreader.lastError().isValid()) {
                QMessageBox::information(this, "DB Error", dbreader.lastError().text());
                return;
            } else {
                MsgDialog *msgFrame = new MsgDialog(this, "Saved Successfully");
                msgFrame->show();

                for (int row = 0; row < ui->tableEmp->rowCount(); ++row) {
                    if (ui->tableEmp->item(row, 0)->text().toInt() == pkd_employee) {
                        QTableWidgetItem *item = new QTableWidgetItem(QString::number(ui->tableEmp->item(row, 2)->text().toInt()+1));
                        item->setTextAlignment(Qt::AlignCenter);
                        item->setForeground(Qt::yellow);
                        ui->tableEmp->setItem(row, 2, item);
                    }
                }
                for (int row = 0; row < ui->tableEmp->rowCount(); ++row) {
                    if (ui->tableEmp->item(row, 0)->text().toInt() == del_employee) {
                        QTableWidgetItem *item = new QTableWidgetItem(QString::number(ui->tableEmp->item(row, 3)->text().toInt()+1));
                        item->setTextAlignment(Qt::AlignCenter);
                        item->setForeground(Qt::yellow);
                        ui->tableEmp->setItem(row, 3, item);
                    }
                }
            }
        }
        this->clearData();
        ui->tableEmp->sortByColumn(2, Qt::DescendingOrder);
    }
    else if (ui->lEScanCode->text().contains('/')) {
        this->clearData();

        QSqlQuery dbreader("SELECT SAL.sales_valid, SAL.sale_type, CUST.cust_tname, CUST.cust_tadd1, CUST.cust_tadd2, SAL.voucher_no, SAL.status, SAL.del_date, SAL.bill_del, SAL.packed_by[1] AS packed_by, SAL.supervisor_id[1] AS supervisor_id, IUR.big_unit"
                           " FROM sales SAL"
                           " INNER JOIN customers CUST ON CUST.cust_id = SAL.sale_cust_id"
                           " LEFT JOIN LATERAL ("
                               " SELECT true AS big_unit"
                                   " FROM sale_details SD"
                                        " INNER JOIN item_unit_rates IUR ON IUR.item_id = SD.item_id AND IUR.unit_id = SD.unit_id"
                               " WHERE SD.voucher_no = SAL.voucher_no AND IUR.big_unit = false LIMIT 1"
                           " ) IUR ON TRUE"
                           " WHERE SAL.bill_refno = '"+ui->lEScanCode->text()+"' AND SAL.status = true ORDER BY SAL.voucher_no DESC LIMIT 1;");
        if (dbreader.next()) {
            if (dbreader.value("bill_del").toBool()) {
                MsgDialog *msgFrame = new MsgDialog(this, "பில் ஏற்கனவே டெலிவரி செய்யப்பட்டுள்ளது");
                msgFrame->show();
            } else if (dbreader.value("sales_valid").toBool() == false && dbreader.value("sale_type").toString() == "Cash") {
                MsgDialog *msgFrame = new MsgDialog(this, "இந்த பில்லிற்கு பணம் பெறவில்லை");
                msgFrame->show();
            } else {
                ui->lblBillNoTxt->setText("Bill No : ");
                ui->lblBillNo->setText(ui->lEScanCode->text());
                ui->lEScanCode->clear();
                ui->lblCustomer->setText(dbreader.value("cust_tname").toString());
                ui->lblAddress->setText(dbreader.value("cust_tadd1").toString());
                ui->lblPlace->setText(dbreader.value("cust_tadd2").toString());
                voucher_no = dbreader.value("voucher_no").toInt();
                small_unit = dbreader.value("big_unit").toBool();
                sal_order = false;

                for (int i = 0; i < emp_list.count(); ++i) {
                    EmpParameters param = emp_list.at(i);
                    if (param.emp_id == dbreader.value("packed_by").toInt()) {
                        i = emp_list.count();
                        pkd_employee = dbreader.value("packed_by").toInt();
                        ui->lblPackedEmpImage->setPixmap(param.pixmap);
                        ui->lblPackedEmpImage->setScaledContents( true );
                    }
                }
            }
        } else {
            MsgDialog *msgFrame = new MsgDialog(this, "பில் எண்ணை சரிபார்க்கவும்");
            msgFrame->show();
        }

        if (dbreader.lastError().isValid()) {
            MsgDialog *msgFrame = new MsgDialog(this, dbreader.lastError().text());
            msgFrame->show();
            qDebug() << dbreader.lastError().text();
        }
        ui->lEScanCode->clear();
    }
    else {
        this->clearData();

        QSqlQuery dbreader("SELECT CUST.cust_tname, CUST.cust_tadd1, CUST.cust_tadd2, SO.voucher_no, SO.packed_by[1] AS packed_by, SO.so_completed"
                           " FROM sales_orders SO"
                           " INNER JOIN customers CUST ON CUST.cust_id = SO.so_cust_id"
                           " WHERE SO.so_no = "+ui->lEScanCode->text()+" AND SO.status = true ORDER BY SO.voucher_no DESC LIMIT 1;");
        if (dbreader.next()) {
            if (dbreader.value("so_completed").toBool()) {
                MsgDialog *msgFrame = new MsgDialog(this, "ஆர்டர் பில்லாக எடுக்கப்பட்டுள்ளது");
                msgFrame->show();
            } else {
                ui->lblBillNoTxt->setText("Order No : ");
                ui->lblBillNo->setText(ui->lEScanCode->text());
                ui->lblCustomer->setText(dbreader.value("cust_tname").toString());
                ui->lblAddress->setText(dbreader.value("cust_tadd1").toString());
                ui->lblPlace->setText(dbreader.value("cust_tadd2").toString());
                voucher_no = dbreader.value("voucher_no").toInt();
                sal_order = true;

                for (int i = 0; i < emp_list.count(); ++i) {
                    EmpParameters param = emp_list.at(i);
                    if (param.emp_id == dbreader.value("packed_by").toInt()) {
                        i = emp_list.count();
                        pkd_employee = dbreader.value("packed_by").toInt();
                        ui->lblPackedEmpImage->setPixmap(param.pixmap);
                        ui->lblPackedEmpImage->setScaledContents( true );
                    }
                }
            }
        } else {
            MsgDialog *msgFrame = new MsgDialog(this, "ஆர்டர் எண்ணை சரிபார்க்கவும்");
            msgFrame->show();
        }
        ui->lEScanCode->clear();
    }
}

void MainWindow::clearData()
{
    ui->lblBillNo->clear();
    ui->lblCustomer->clear();
    ui->lblAddress->clear();
    ui->lblPlace->clear();
    voucher_no = 0;
    pkd_employee = 0;
    del_employee = 0;
    sal_order = false;
    small_unit = false;
    ui->lblPackedEmpImage->setPixmap(QPixmap());
    ui->lblDelEmpImage->setPixmap(QPixmap());
}
