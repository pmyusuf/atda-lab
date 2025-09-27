#ifndef QLABREPORTDLG_H
#define QLABREPORTDLG_H

#include <QDialog>
#include <QListWidget>

namespace Ui {
class QLabReportDlg;
}

class QLabReportDlg : public QDialog
{
    Q_OBJECT

public:
	explicit QLabReportDlg(QWidget *parent = 0);
	~QLabReportDlg();
	void clear();
	void fillReport(QStringList errs);
	void appendReport(QString name, QStringList errs);

private:
	Ui::QLabReportDlg *ui;
};

#endif // QLABREPORTDLG_H
