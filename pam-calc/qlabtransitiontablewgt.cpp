#include "qlabtransitiontablewgt.h"
#include "ui_qlabtransitiontablewgt.h"
#include <QDebug>
#include <QtMath>
#include <QVector>
#include <vector>
#include <math.h>
using namespace std;
QLabTransitionTableWgt::QLabTransitionTableWgt(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::QLabTransitionTableWgt)
{
    ui->setupUi(this);


      //connect(this, SIGNAL(setVar(QObject*)), this, SLOT(setLabels(QObject*)));
    connect(this, SIGNAL(setVar(QObject*)), this, SLOT(setLabels(QObject*)));
      //qDebug() << "Connection success: " << connect(this, SIGNAL(setVar(QObject*)), this, SLOT(setLabels(QObject*)));
}

void QLabTransitionTableWgt::connectModules(QLabDataBase* db)
{
    currentDB = db;

}

void QLabTransitionTableWgt::setLabels(QObject* obj)
{
    ui->labelZero->setText(obj->property("zero").toString());
    ui->labelOne->setText(obj->property("one").toString());
    Convertation(obj);

}



bool QLabTransitionTableWgt::isOK()
{
    if (ui->tableWidgetTransitionTable->isOK())
        return true;
    else
        return false;
}

//QLabTransitionTableWgt::~QLabTransitionTableWgt()
//{
//    delete ui;
//}

QTransitionTableWgt::QTransitionTableWgt(QWidget *parent) : QTableWidget(parent)
{
    setColumnCount(9);
    setRowCount(6);

    for (int i = 0; i < rowCount(); i++) {
        for (int j = 0; j < columnCount(); j++) {
            QTableWidgetItem *item = new QTableWidgetItem("");
            item->setTextAlignment(Qt::AlignCenter);
            setItem(i, j, item);
        }
    }

    QTableWidgetItem *headerItemText;

    setSpan(0, 0, 4, 1); // Установка заголовков для "Входной сигнал"
    headerItemText = new QTableWidgetItem("Входной сигнал");
    headerItemText->setTextAlignment(Qt::AlignCenter);
    headerItemText->setBackground(Qt::gray);
    headerItemText->setFlags(headerItemText->flags() & ~Qt::ItemIsEditable);
    setItem(0, 0, headerItemText);

    setSpan(0, 1, 1, 8); // объединяем ячейки для заголовка "Выходной сигнал"
    headerItemText = new QTableWidgetItem("Выходной сигнал");
    headerItemText->setTextAlignment(Qt::AlignCenter);
    headerItemText->setBackground(Qt::gray);
    headerItemText->setFlags(headerItemText->flags() & ~Qt::ItemIsEditable);
    setItem(0, 1, headerItemText);

    setSpan(2, 1, 1, 8); // объединяем ячейки для заголовка "Внутреннее состояние"
    headerItemText = new QTableWidgetItem("Внутреннее состояние");
    headerItemText->setTextAlignment(Qt::AlignCenter);
    headerItemText->setBackground(Qt::gray);
    headerItemText->setFlags(headerItemText->flags() & ~Qt::ItemIsEditable);
    setItem(2, 1, headerItemText);

    QTransitionTableHeaderWgt *headerItem;

    // Заполнение первого столбца под "Входной сигнал"
    for (int i = 4; i < rowCount(); i++) {
        headerItem = new QTransitionTableHeaderWgt(this);
        headerItem->setHeaderText(QString("X = %1").arg(i-4));
        setCellWidget(i, 0, headerItem);
    }

    // Заполнение третьей строки под "Внутреннее состояние"
    for (int i = 1; i < columnCount(); i++) {
        headerItem = new QTransitionTableHeaderWgt(this);
        headerItem->setHeaderText(QString("a%1").arg(i-1));
        setCellWidget(3, i, headerItem);
    }
}

//void QTransitionTableWgt::setSymbols(QVector<QString> symbols)
//{
//    currentSymbols = symbols;
//}

bool QTransitionTableWgt::isOK()
{
//    if (!isTested) {

//        isTested = true;
//        testResult = true;

//        for (int i = 1; i < rowCount(); i++)
//            if (getDBSymbol(item(i, 5)->text()) != getTableSymbol(i)) {
//                testResult = false;
//                break;
//            }

//        if (testResult)
//            funcsIsValid();
//    }

    return true;
}

QString QTransitionTableWgt::getTableSymbol(int row)
{
    return item(row, 6)->text() +
            item(row, 7)->text() +
            item(row, 8)->text() +
            item(row, 9)->text() +
            item(row, 10)->text() +
            item(row, 11)->text() +
            item(row, 12)->text();

}

QString QTransitionTableWgt::getDBSymbol(QString sym)
{
    if (sym != "*") {
        for (int i = 0; i < currentSymbols.size(); i++)
            if (sym[0] == currentSymbols[i][0])
                return currentSymbols[i].right(7);
        return "";
    } else
        return "*******";
}

void QTransitionTableWgt::resizeEvent(QResizeEvent *event)
{
    if (event->size() != event->oldSize())
        adoptColumnsWidth();
    QTableWidget::resizeEvent(event);
}



void QTransitionTableWgt::adoptColumnsWidth()
{
    int newColWidth = 0;

    if (verticalScrollBar()->isVisible())
        newColWidth = (width() - verticalScrollBar()->width()) / columnCount();
    else
        newColWidth = width() / columnCount();

    for (int i = 0; i < columnCount(); i++) {
        setColumnWidth(i, newColWidth - 1);
    }
}

//void QTransitionTableWgt::sendCurrentSymbol()
//{
//    if (selectedItems()[0]->row() != lastRow && selectedItems()[0]->row() > 0) {
//        lastRow = selectedItems()[0]->row();
////        symbolChanged(getDBSymbol(item(lastRow, 5)->text()));
//    }
//}



void QTransitionTableHeaderWgt::setHeaderText(QString text)
{
    setHtml(text);
    setAlignment(Qt::AlignCenter);
    setFrameStyle(QFrame::NoFrame);
    viewport()->setAutoFillBackground(false);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

void QLabTransitionTableWgt::on_pushButtonCheck_clicked()
{

    showErrMsgSignal();
}
void QLabTransitionTableWgt::on_pushButtonCheck_clicked2()
{

    showErrMsg();
}



void QLabTransitionTableWgt::showErrMsgSignal(int errCode)
{

    QString title;
    if (errCode == 0)
        title = "Таблица состояний заполнена верно!";
    else
        title = "Таблица состояний заполнена неверно!";

    QMessageBox msg(errCode == 0 ? QMessageBox::Information : QMessageBox::Warning,
                    "Внимание!",
                    title,
                    QMessageBox::Cancel);
    msg.setButtonText(QMessageBox::Cancel, "&Закрыть");
    msg.exec();
}

void QLabTransitionTableWgt::showErrMsg(int errCode)
{
    QString title;
    if (errCode == 0)
        title = "Таблица выходных сигналов заполнена верно!";
    else
        title = "Таблица выходных сигналов заполнена неверно!";

    QMessageBox msg(errCode == 0 ? QMessageBox::Information : QMessageBox::Warning,
                    "Внимание!",
                    title,
                    QMessageBox::Cancel);
    msg.setButtonText(QMessageBox::Cancel, "&Закрыть");
    msg.exec();
}

void QLabTransitionTableWgt::showErrMsg()
{

    if (ui->tableWidgetTransitionTable->isOK())
        showErrMsg(0);
    else
        showErrMsg(1);


}


void QLabTransitionTableWgt::showErrMsgSignal()
{





    QVector<QVector<int>> cells = {{1,2},{1,3},{1,4},{1,5},{1,6},{1,7},{1,8} };
    QVector<QString> expectedValues = { "1","2","1,2","3","1,3","2,3","1,2,3"};

    std::vector<int> expectedTransitions = {2, 3, 4, 5, 6, 7};
    int numStates = 6;
    int  numInputs = 6;
    std::vector<int> expectedTransitions1 = {4, 3, 2, 1, 0};


      qDebug() << "stdVector для 0:" << stdVectorZero;
      qDebug() << "stdVector для 1:" << stdVectorOne;



    if (ui->tableWidgetTransitionTable->checkTable(ui->tableWidgetTransitionTable, stdVectorZero, numStates, numInputs)
        && ui->tableWidgetTransitionTable->checkTable1(ui->tableWidgetTransitionTable, stdVectorOne))

        showErrMsgSignal(0); // всё верно

    else

        showErrMsgSignal(1); // есть ошибки

    if (ui->tableWidgetTransitionTable->checkCellsTransition(cells,expectedValues))
        showErrMsg(0); // всё верно

    else

        showErrMsg(1); // есть ошибки

    std::vector<std::pair<int,int>> result = getCellsNotInCheckRange(ui->tableWidgetTransitionTable, stdVectorOne);

    qDebug() << "незаполненные ячейки" <<result;










}

bool QTransitionTableWgt::checkCellsTransition(const QVector<QVector<int>> &cells, const QVector<QString> &expectedValues)
{
    bool allMatch = true;
    for (int i = 0; i < cells.size(); ++i)
    {
        int row = cells[i][0];
        int col = cells[i][1];
        QString currentVal = item(row, col)->text();

        if (currentVal != expectedValues[i])
        {

            allMatch = false;
            // Можно вывести предупреждение, если нужно.
        }

    }
    return allMatch;
}

bool QTransitionTableWgt::checkTable(QTableWidget* table,
                               const std::vector<int>& expectedTransitions,
                               int numStates,
                               int numInputs) {






    int index = 1;
    int count1 = 1;
    for (int state = 4; state >=1 && count1 < expectedTransitions.size()-1; ++state) {
        for (int inputIdx = 1+expectedTransitions[0]; inputIdx >= 1 && count1 < expectedTransitions.size(); ++inputIdx) {
            // Предполагается, что таблица организована как:
            // Строки - состояния, столбцы - входные сигналы
            // или наоборот, подстроить по структуре вашей таблицы
            int col = inputIdx;
            int row = state; // или другой индекс, уточните

            QTableWidgetItem* item = table->item(row, col);
            if (!item) {
                qDebug() << "Пустая ячейка в" << row << col;
                return false;
            }
            bool ok;
            int actualTransition = item->text().toInt(&ok);
            if (!ok) {

                qDebug() << "Некорректное число в" << row << col;
                return false;
            }
            if (actualTransition != expectedTransitions[index]) {
                qDebug() << "Несовпадение в" << row << col
                         << ": ожидалось" << expectedTransitions[index]
                         << ", получено" << actualTransition;
                return false;
            }
            ++count1;
            ++index;

        }
    }






    return true; // Все проверки прошли успешно
}
bool QTransitionTableWgt::checkTable1(QTableWidget* table,
                                     const std::vector<int>& expectedTransitions1
                                     ) {
    int index = 1;
    int count = 0;
    for (int state = 5; state >=1 && count < expectedTransitions1.size()-1 ; --state) {
        for (int inputIdx = 1+expectedTransitions1[0]; inputIdx >= 1 && count < expectedTransitions1.size()-1; --inputIdx) {
            // Предполагается, что таблица организована как:
            // Строки - состояния, столбцы - входные сигналы
            // или наоборот, подстроить по структуре вашей таблицы
            int col = inputIdx;
            int row = state; // или другой индекс, уточните

            QTableWidgetItem* item = table->item(row, col);
            if (!item) {
                qDebug() << "Пустая ячейка в" << row << col;
                return false;
            }
            bool ok;
            int actualTransition = item->text().toInt(&ok);
            if (!ok) {
                qDebug() << table->item(row, col);
                qDebug() << "Некорректное число в" << row << col;
                return false;
            }
            if (actualTransition != expectedTransitions1[index]) {
                qDebug() << "Несовпадение в" << row << col
                         << ": ожидалось" << expectedTransitions1[index]
                         << ", получено" << actualTransition;
                return false;
            }
            ++count;
            ++index;

        }

    }

    return true; // Все проверки прошли успешно
}

void QLabTransitionTableWgt::Convertation(QObject* obj)
{
    qDebug() << "Значение свойства 'one':" << obj->property("one").toString();
    QString one = obj->property("one").toString();
    QString zero = obj->property("zero").toString();
    // Разбиваем строку на список строк
    QStringList list = one.split(' ', Qt::SkipEmptyParts);
    QStringList list1 = zero.split(' ', Qt::SkipEmptyParts);

    // Создаём QVector<int> и заполняем его
    QVector<int> qVector;
    for (const QString &s : list) {
        bool ok;
        int num = s.toInt(&ok);
        if (ok) {
            qVector.append(num);
        }
    }
    QVector<int> qVector1;
    for (const QString &s1 : list1) {
        bool ok1;
        int num1 = s1.toInt(&ok1);
        if (ok1) {
            qVector1.append(num1);
        }
    }

    // Теперь конвертируем QVector<int> в std::vector<int>
    stdVectorOne= std::vector<int> (qVector.begin(), qVector.end());
    stdVectorZero= std::vector<int> (qVector1.begin(), qVector1.end());


    qDebug() << "Значение свойства 'Zero':" << stdVectorZero;
    qDebug() << "Значение свойства 'One':" << stdVectorOne;
    qDebug() << "Значение свойства 'zero':" << obj->property("zero").toString();

}

// Эта функция возвращает список ячеек таблицы, которые не входят в диапазон проверяемых ячеек
std::vector<std::pair<int,int>> QLabTransitionTableWgt:: getCellsNotInCheckRange(QTableWidget* table,
                                                         const std::vector<int>& expectedTransitions)
{
    std::vector<std::pair<int,int>> allCells;

    int rowCount = table->rowCount();
    int colCount = table->columnCount();

    // Заполняем список всех ячеек таблицы
    for (int row = 5; row < 6; ++row) {
        for (int col = 1; col < colCount; ++col) {
            allCells.emplace_back(row, col);
        }
    }
    qDebug()<<colCount<<"Razmer";

    // Определяем диапазон проверяемых строк и столбцов по вашему исходному коду
    // В вашем коде строки идёт от 4 до 1 (обратный цикл)
    int startRow = 5;
    int endRow = 1;

    // Диапазон столбцов зависит от expectedTransitions[0]
    int startCol = 1 + expectedTransitions[0];
    int endCol = 1;

    // Удаляем из allCells те ячейки, которые участвуют в проверке
    int razmer=expectedTransitions.size()-(8-expectedTransitions.size());
    qDebug()<<razmer<<"Razmer2";

    for (int row = startRow; row >= endRow; --row) {
        for (int col = startCol; col >= expectedTransitions[expectedTransitions.size() - 3]; --col) {
            auto it = std::find(allCells.begin(), allCells.end(), std::make_pair(row, col));
            qDebug()<<col<<"cols";
            if (it != allCells.end()) {
                allCells.erase(it);
            }
        }
    }

    // Теперь allCells содержит ячейки, которые вне диапазонов проверок
    return allCells;
}

