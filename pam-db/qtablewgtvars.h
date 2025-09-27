#ifndef QTABLEWGTVARS_H
#define QTABLEWGTVARS_H

#include <QTableWidget>
#include <QResizeEvent>
#include <QHeaderView>
#include <QScrollBar>

#include "qlabdatabase.h"

class QTableWgtVars : public QTableWidget
{
    Q_OBJECT

    public:
        explicit QTableWgtVars(QWidget *parent = 0);

    signals:
        void varChanged(int row);
        void varLoaded(int row);

    public slots:
        void addVar(QObject *obj = {});
        void addRow(int row, int col, QString elem, bool edit);
        void delVar();
        void upVar();
        void downVar();
        void connectDB(QLabDataBase *db);
        void varLoad(int row);

        void comboBoxChanged(int row, int col, int index);
        void tableWidgetItemChanged(QTableWidgetItem *item);

    private slots:
        void fSyncDB(int row, int col, QString item);
//        void fFindItemToSync(QTableWidgetItem *item);

    protected:
        void resizeEvent(QResizeEvent *event);

    private:
        QLabDataBase *fDB = Q_NULLPTR;
        int fInsertedRow = -1;
};

#endif // QTABLEWGTVARS_H
