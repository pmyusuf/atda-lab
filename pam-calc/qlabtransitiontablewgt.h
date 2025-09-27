#ifndef QLABTRANSITIONTABLEWGT_H
#define QLABTRANSITIONTABLEWGT_H

#include <QWidget>
#include <QTableWidget>
#include <QTextBrowser>
#include <QResizeEvent>
#include <QScrollBar>
#include <QMessageBox>
#include <QLineEdit>
#include <QValidator>


#include "qlabdatabase.h"
#include "qfileworker.h"

#include "qindwgt.h"

namespace Ui {
    class QLabTransitionTableWgt;
}

class QTransitionTableHeaderWgt : public QTextBrowser
{
    Q_OBJECT

    public:
        explicit QTransitionTableHeaderWgt(QWidget *parent = 0) : QTextBrowser(parent) {}

    public slots:
        void setHeaderText(QString text);

    protected:
//        void keyPressEvent(QKeyEvent *e) {e->accept();}
//        void mouseDoubleClickEvent(QMouseEvent *e) {e->accept();}
//        void mouseMoveEvent(QMouseEvent *e) {e->accept();}
//        void mousePressEvent(QMouseEvent *e) {e->accept();}
};

class QTransitionTableWgt : public QTableWidget
{
    Q_OBJECT

    private:
        QString currentVar;
        QVector<QString> currentSymbols;
        bool isTested = false;
        bool testResult = false;
        int lastRow = 0;

    signals:
//        void symbolChanged(QString);
        void funcChanged(int, QString);
        void funcsIsValid();
        void dataEdited();

    public:
        QTransitionTableWgt(QWidget *parent = nullptr);
        bool isOK();
        void saveData(QFileWorker* stream);
        bool checkCellsTransition(const QVector<QVector<int>> &cells, const QVector<QString> &expectedValues);
        void openData(QFileWorker* stream);
        bool checkTable(QTableWidget* table, const std::vector<int>& expectedTransitions,int numStates,
                        int numInputs);
        bool checkTable1(QTableWidget* table,const std::vector<int>& expectedTransitions1);





    protected:
        QString getDBSymbol(QString sym);
        QString getTableSymbol(int row);
        void resizeEvent(QResizeEvent *event);
//        void keyPressEvent(QKeyEvent *event);
//        void toggleTableItem(int row, int column);

    private:
        QIndWgt *currentIndicator;
        bool adoptOptionState = 0;
        void adoptColumnsWidth();

    protected slots:
//        void sendCurrentSymbol();
//        void sendFunc(int num);
//        void itemKeyPressed(QKeyEvent* event);
//        void clickedTableItem(QTableWidgetItem* item);

    public slots:

//        void adoptOptionToggled(bool state);
//        void setVar(QString var);
//        void setSymbols(QVector<QString> symbols);
          //void setVar(QObject* obj);
};

class QLabTransitionTableWgt : public QWidget
{
    Q_OBJECT

    signals:
        //void setVar(QString);
        void setVar(QObject*);
        void funcChanged(int, QString);
        void funcsIsValid();
        void dataEdited();

    public:
        explicit QLabTransitionTableWgt(QWidget *parent = 0);
        void connectModules(QLabDataBase* db);
        void saveData(QFileWorker* stream);
        void openData(QFileWorker* stream);
        void Convertation(QObject* obj);
        std::vector<std::pair<int,int>> getCellsNotInCheckRange(QTableWidget* table,
                                                                 const std::vector<int>& expectedTransitions);


        bool isOK();

    private slots:
        void on_pushButtonCheck_clicked();
        void on_pushButtonCheck_clicked2();

    protected slots:
        void showErrMsg(int errCode);
        void showErrMsgSignal(int errCode);

    public slots:
        void showErrMsg();
        void showErrMsgSignal();
        void setLabels(QObject* obj);




    private:
        Ui::QLabTransitionTableWgt *ui;
        QLabDataBase* currentDB;
        QTransitionTableWgt *TransitionTable;
        std::vector<int> stdVectorOne;
        std::vector<int> stdVectorZero;
};



#endif // QLABTRANSITIONTABLEWGT_H
