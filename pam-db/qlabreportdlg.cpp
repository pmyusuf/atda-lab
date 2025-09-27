#include "qlabreportdlg.h"
#include "ui_qlabreportdlg.h"

QLabReportDlg::QLabReportDlg(QWidget *parent) :
    QDialog(parent),
	ui(new Ui::QLabReportDlg)
{
    ui->setupUi(this);
}

QLabReportDlg::~QLabReportDlg()
{
	delete ui;
}

void QLabReportDlg::clear()
{
	ui->listWidgetReport->clear();
}

void QLabReportDlg::fillReport(QStringList errs)
{
	clear();
	ui->listWidgetReport->addItems(errs);
	ui->listWidgetReport->addItem("");
}

void QLabReportDlg::appendReport(QString name, QStringList errs)
{
	ui->listWidgetReport->addItem(name);
	ui->listWidgetReport->addItems(errs);
	ui->listWidgetReport->addItem("");
}
