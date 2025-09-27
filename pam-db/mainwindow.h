#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLayout>
#include <QTableWidget>
#include <QFileDialog>
#include <QPushButton>
#include <QMessageBox>

#include "qlabdatabase.h"
#include "qlabreportdlg.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void on_pushButtonClose_clicked();
    void on_pushButtonSave_clicked();
    void on_pushButtonOpen_clicked();
    void on_pushButtonCheck_clicked();
	void on_pushButtonUp_clicked();
    void on_pushButtonDown_clicked();

    void on_pushButtonAddVar_clicked();

private:
    Ui::MainWindow *ui;
    QLabDataBase *fDB = Q_NULLPTR;
	QLabReportDlg *fReportDlg = Q_NULLPTR;

};

#endif // MAINWINDOW_H
