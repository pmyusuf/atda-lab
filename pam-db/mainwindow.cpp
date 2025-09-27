#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QObject>
#include <QCoreApplication>
#include <QMetaProperty>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    fDB = new QLabDataBase(this);

    QTableWgtVars *varsWgt = ui->tableWidgetVars;
    varsWgt->connectDB(fDB);

    connect(ui->pushButtonDelVar, SIGNAL(clicked()), ui->tableWidgetVars, SLOT(delVar()));

	fReportDlg = new QLabReportDlg(this);
}

MainWindow::~MainWindow()
{
	if (!fDB->isSaved()) {
		QString addition = "";
		if (!fDB->checkDB())
			addition = "\n\nДанные содержат ошибки!";
		QMessageBox msg(QMessageBox::Warning,
						"Внимание!",
						"Все несохранённые данные будут утеряны!\n"
						"Сохранить перед закрытием?" + addition,
						QMessageBox::Yes | QMessageBox::No);
		msg.setButtonText(QMessageBox::Yes, "&Да");
		msg.setButtonText(QMessageBox::No, "&Нет");
		msg.setDefaultButton(QMessageBox::Yes);

		if (msg.exec() == QMessageBox::Yes) {
            QString defaultFileName = "VariantList.pam-db"; // Заранее указанное имя файла
            QString fn = QFileDialog::getSaveFileName(this, "Выберите файл", defaultFileName, "*.pam-db");
			if (0 < fn.length()) {
                if (!fn.endsWith(".pam-db", Qt::CaseInsensitive))
                    fn += ".pam-db";
				fDB->saveDB(fn);
			}
		}
	}
    delete fDB;
	delete fReportDlg;
	delete ui;
}


void MainWindow::on_pushButtonClose_clicked()
{
    close();
}

void MainWindow::on_pushButtonSave_clicked()
{
	fReportDlg->setVisible(false);
	if (!fDB->checkDB()) {
		QMessageBox msg(QMessageBox::Warning,
						"Внимание!",
						"Обнаружены ошибки! Продолжить сохранение?",
						QMessageBox::No | QMessageBox::Yes | QMessageBox::Open);
		msg.setButtonText(QMessageBox::No, "&Нет");
		msg.setButtonText(QMessageBox::Yes, "&Да");
		msg.setButtonText(QMessageBox::Open, "&Подробнее");
		msg.setDefaultButton(QMessageBox::Open);
		switch (msg.exec()) {
			case QMessageBox::Open:
				on_pushButtonCheck_clicked();
				return;
				break;
			case QMessageBox::No:
				return;
				break;
		}
	}

    QString fn = QFileDialog::getSaveFileName(this, "Выберите файл", "", "*.pam-db");
	if (0 < fn.length()) {
        if (!fn.endsWith(".pam-db", Qt::CaseInsensitive))
            fn += ".pam-db";
		fDB->saveDB(fn);
	}
}

void MainWindow::on_pushButtonOpen_clicked()
{
    QString fn = QFileDialog::getOpenFileName(this, "Выберите файл", "", "*.pam-db");
    if (0 < fn.length()) {
        if (!fn.endsWith(".pam-db", Qt::CaseInsensitive))
            fn += ".pam-db";
        fDB->openDB(fn);
    }
}

void MainWindow::on_pushButtonCheck_clicked()
{
	if (!fDB->checkDB()) {
		fReportDlg->fillReport(fDB->errReport());
		if (!fReportDlg->isVisible()) {
			fReportDlg->showNormal();
		}
	} else {
		QMessageBox msg(QMessageBox::Information,
						"Внимание!",
						"Ошибок не обнаружено!",
						QMessageBox::Cancel);
		msg.setButtonText(QMessageBox::Cancel, "&Закрыть");
		msg.exec();
	}
}

void MainWindow::on_pushButtonUp_clicked()
{
	ui->tableWidgetVars->upVar();
}

void MainWindow::on_pushButtonDown_clicked()
{
	ui->tableWidgetVars->downVar();
}

void MainWindow::on_pushButtonAddVar_clicked()
{
    QObject *data = new QObject();
    data->setProperty("zero", ui->lineEdit->text());
    data->setProperty("one",  ui->lineEdit_2->text());
    data->setProperty("basis", ui->comboBoxBasis->currentText());
    data->setProperty("trigger", ui->comboBoxTrigger->currentText());

    ui->tableWidgetVars->addVar(data);
}

