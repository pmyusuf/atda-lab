#include "qlabstructuretablewgt.h"
#include "ui_qlabstructuretablewgt.h"
#include <QDebug>
#include <QtMath>
#include <QVector>
#include <math.h>

QLabStructureTableWgt::QLabStructureTableWgt(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::QLabStructureTableWgt)
{
    ui->setupUi(this);

    //    connect(ui->tableWidgetStructureTable, SIGNAL(funcChanged(int, QString)), this, SIGNAL(funcChanged(int, QString)));
    //    connect(ui->tableWidgetStructureTable, SIGNAL(funcsIsValid()), this, SIGNAL(funcsIsValid()));
    //    connect(ui->tableWidgetStructureTable, SIGNAL(dataEdited()), this, SIGNAL(dataEdited()));

    qDebug() << "Connection success: " << connect(this, SIGNAL(setVar(QObject*)), this, SLOT(setLabels1(QObject*)));
    qDebug() << "Таблица построена: " ;
}




void QLabStructureTableWgt::connectModules(QLabDataBase* db)
{
    currentDB = db;
}

void QStructureTableWgt::connectModules1(QLabDataBase* db)
{
    currentDB = db;
}


void QLabStructureTableWgt::setLabels1(QObject* obj)
{
    ui->labelZero->setText(obj->property("zero").toString());
    ui->labelOne->setText(obj->property("one").toString());
    Convertation(obj);
    //QStructureTableWgt(obj,nullptr);

}


bool QLabStructureTableWgt::isOK()
{
    if (ui->tableWidgetStructureTable->isOK())
        return true;
    else
        return false;
}

QStructureTableWgt::QStructureTableWgt(QObject* obj,QWidget *parent) : QTableWidget(parent)
{

 trigger_index = obj->property("trigger").toInt();
 qDebug() << trigger_index << "index2";

    setColumnCount(12);
    setRowCount(18);

    for (int i = 0; i < rowCount(); i++) {
        for (int j = 0; j < columnCount(); j++) {
            QTableWidgetItem *item = new QTableWidgetItem("");
            item->setTextAlignment(Qt::AlignCenter);
            if (j != 4) item->setFlags(item->flags() & ~Qt::ItemIsEditable);

            if (i > 1 && j != 0 && j != 4 && j != 8){
                item->setText("0");
            }else{
                item->setText("");
            }

            setItem(i, j, item);
        }
    }

    QTableWidgetItem *headerItemText;
    QStructureTableHeaderWgt *headerItem;

    setSpan(0, 0, 2, 1); // Установка заголовков для "Исходного состояния"
    headerItemText = new QTableWidgetItem("Исх. сост., a");
    headerItemText->setTextAlignment(Qt::AlignCenter);
    headerItemText->setBackground(Qt::gray);
    headerItemText->setFlags(headerItemText->flags() & ~Qt::ItemIsEditable);
    setItem(0, 0, headerItemText);

    // Заполнение первого столбца под "Исходящее состояние"
    int init_state = 0;
    for (int i = 2; i < rowCount(); i++) {
        if (i == 10){
            init_state = 0;
        }
        headerItem = new QStructureTableHeaderWgt(this);
        headerItem->setHeaderText(QString("%1").arg(init_state));
        setCellWidget(i, 0, headerItem);
        init_state++;
    }

    setSpan(0, 1, 1, 3); // объединяем ячейки для заголовка "Кода исходного состояния"
    headerItemText = new QTableWidgetItem("Код исх. сост.");
    headerItemText->setTextAlignment(Qt::AlignCenter);
    headerItemText->setBackground(Qt::gray);
    headerItemText->setFlags(headerItemText->flags() & ~Qt::ItemIsEditable);
    setItem(0, 1, headerItemText);

    // Заполнение под стройкой "Код исходного состояния"
    for (int i = 1; i < 4; i++) {
        headerItem = new QStructureTableHeaderWgt(this);
        headerItem->setHeaderText(QString("Q<span style=\" vertical-align:sub;\">%1</span>").arg(4 - i));
        setCellWidget(1, i, headerItem);
    }

    setSpan(0, 4, 2, 1); // объединяем ячейки для заголовка "Следующего состояния"
    headerItemText = new QTableWidgetItem("След. сост., a");
    headerItemText->setTextAlignment(Qt::AlignCenter);
    headerItemText->setBackground(Qt::gray);
    headerItemText->setFlags(headerItemText->flags() & ~Qt::ItemIsEditable);
    setItem(0, 4, headerItemText);

//    for (int i = 2; i < rowCount(); i++) {
//        QTableWidgetItem *item = new QTableWidgetItem("");
//        item->setTextAlignment(Qt::AlignCenter);
//        item->setFlags(item->flags() & Qt::ItemIsEditable);
//        setItem(i, 4, item);
//    }



    setSpan(0, 5, 1, 3); // объединяем ячейки для заголовка "Кода следующего состояния"
    headerItemText = new QTableWidgetItem("Код след. сост.");
    headerItemText->setTextAlignment(Qt::AlignCenter);
    headerItemText->setBackground(Qt::gray);
    headerItemText->setFlags(headerItemText->flags() & ~Qt::ItemIsEditable);
    setItem(0, 5, headerItemText);

    // Заполнение под стройкой "Код следующего состояния"
    for (int i = 5; i < 8; i++) {
        headerItem = new QStructureTableHeaderWgt(this);
        headerItem->setHeaderText(QString("Q<span style=\" vertical-align:sub;\">%1</span>").arg(8 - i));
        setCellWidget(1, i, headerItem);
    }



    setSpan(0, 8, 2, 1); // объединяем ячейки для заголовка "Входного сигнала"
    headerItemText = new QTableWidgetItem("Вх. сигн., X");
    headerItemText->setTextAlignment(Qt::AlignCenter);
    headerItemText->setBackground(Qt::gray);
    setItem(0, 8, headerItemText);

    setSpan(0, 9, 1, 6); // объединяем ячейки для заголовка "Функции возбуждения"
    headerItemText = new QTableWidgetItem("Функции возбуждения");
    headerItemText->setTextAlignment(Qt::AlignCenter);
    headerItemText->setBackground(Qt::gray);
    setItem(0, 9, headerItemText);




        for (int i = 0; i < 3; i++)
        {
            int colIndex = 9 + i; // столбец для текущей функции
            headerItem = new QStructureTableHeaderWgt(this);
            headerItem->setHeaderText(QString("T<span style=\" vertical-align:sub;\">%1</span>").arg(3-i));
            setCellWidget(1, colIndex, headerItem);

            // headerItem = new QStructureTableHeaderWgt(this);
            // headerItem->setHeaderText(QString("T<span style=\" vertical-align:sub;\">%1</span>").arg((15 - i)/2));
            // setCellWidget(1, i+1, headerItem);
        }


        setTriggerIndex(trigger_index);




    // Заполнение третьей строки под "Входной сигнал"
    int input_sig = 0;
    for (int i = 2; i < rowCount(); i++) {
        if (i == 10){
            input_sig = 1;
        }
        headerItem = new QStructureTableHeaderWgt(this);
        headerItem->setHeaderText(QString("%1").arg(input_sig));
//        headerItem->setTextAlignment(Qt::AlignCenter);
        setCellWidget(i, 8, headerItem);
    }


    connect(this, SIGNAL(itemDoubleClicked(QTableWidgetItem*)), this, SLOT(clickedTableItem(QTableWidgetItem*)));

}

//void QStructureTableWgt::setSymbols(QVector<QString> symbols)
//{
//    currentSymbols = symbols;
//}

bool QStructureTableWgt::isOK()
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

QString QStructureTableWgt::getTableSymbol(int row)
{
    return item(row, 6)->text() +
            item(row, 7)->text() +
            item(row, 8)->text() +
            item(row, 9)->text() +
            item(row, 10)->text() +
            item(row, 11)->text() +
            item(row, 12)->text();
}

QString QStructureTableWgt::getDBSymbol(QString sym)
{
    if (sym != "*") {
        for (int i = 0; i < currentSymbols.size(); i++)
            if (sym[0] == currentSymbols[i][0])
                return currentSymbols[i].right(7);
        return "";
    } else
        return "*******";
}

void QStructureTableWgt::resizeEvent(QResizeEvent *event)
{
    if (event->size() != event->oldSize())
        adoptColumnsWidth();
    QTableWidget::resizeEvent(event);
}

void QStructureTableWgt::keyPressEvent(QKeyEvent *event)
{
    int row = currentRow();
    int column = currentColumn();
        switch (event->key()) {
//            case Qt::Key_Up:
//                if (1 < row) {
//                    row--;
//                } else {
//                    row = rowCount() - 1;
//                    if (column > 6)
//                        column--;
//                    else
//                        column = 12;
//                }
//                if (column < 6)
//                    column = 6;
//                setCurrentCell(row, column);
//                break;
//            case Qt::Key_Left:
//                if (5 != (column - 1)) {
//                    column--;
//                } else if (1 != row) {
//                    row--;
//                    column = 12;
//                } else {
//                    row = rowCount() - 1;
//                    column = 12;
//                }
//                if (column < 6)
//                    column = 12;
//                setCurrentCell(row, column);
//                break;
//            case Qt::Key_Right:
//                if (columnCount() != (column + 1)) {
//                    column++;
//                } else if (rowCount() != (row + 1)) {
//                    row++;
//                    column = 1;
//                } else {
//                    row = 1;
//                    column = 1;
//                }
//                if (row < 1)
//                    row = 1;
//                if (column < 6)
//                    column = 6;
//                setCurrentCell(row, column);
//                break;
//            case Qt::Key_Down:
//                if (rowCount() > (row + 1)) {
//                    row++;
//                } else {
//                    row = 1;
//                    if (column < 12)
//                        column++;
//                    else
//                        column = 6;
//                }
//                if (column < 6)
//                    column = 6;
//                setCurrentCell(row, column);
//                break;
//            case Qt::Key_Return:
//                if (row > 0 && column > 0)
//                    toggleTableItem(row, column);
//                break;
            case Qt::Key_Space:
                if (row > 0 && column > 0)
                    toggleTableItem(row, column);
                break;
        }
}

void QStructureTableWgt::toggleTableItem(int row, int column)
{
    if (row > 1 && column != 0 && column != 4 && column != 8){
        if (column > 8){
            if (item(row, column)->text() == "0")
                item(row, column)->setText("1");
            // else if (item(row, column)->text() == "1")
            //     item(row, column)->setText("*");
            else
                item(row, column)->setText("0");
        }else {
            if (item(row, column)->text() == "0")
                item(row, column)->setText("1");
            else
                item(row, column)->setText("0");
        }
    }

    isTested = false;
//    sendFunc(column);
    dataEdited();
}

void QStructureTableWgt::adoptColumnsWidth()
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

//void QStructureTableWgt::sendCurrentSymbol()
//{
//    if (selectedItems()[0]->row() != lastRow && selectedItems()[0]->row() > 0) {
//        lastRow = selectedItems()[0]->row();
////        symbolChanged(getDBSymbol(item(lastRow, 5)->text()));
//    }
//}

//void QStructureTableWgt::sendFunc(int num)
//{
//    QString func = "";
//    for (int i = 1; i < rowCount(); i++)
//        func.append(item(i, num)->text());
//    funcChanged(num - 6, func);
//}

void QStructureTableWgt::clickedTableItem(QTableWidgetItem *item)
{
    if (item != 0)
        toggleTableItem(item->row(), item->column());
}

void QStructureTableWgt::itemKeyPressed(QKeyEvent *event)
{
    keyPressEvent(event);
}

//void QStructureTableWgt::setVar(QString var)
//{
//    for (int i = 0; i < rowCount() - 1; i++) {
//        item(i + 1, 5)->setText(QString(var[i]));
//        item(i + 1, 5)->setTextAlignment(Qt::AlignCenter);
//        item(i + 1, 5)->setBackground(Qt::gray);
//    }

//    setCurrentCell(1, 6);
//}

void QStructureTableHeaderWgt::setHeaderText(QString text)
{
    setHtml(text);
    setAlignment(Qt::AlignCenter);
    setFrameStyle(QFrame::NoFrame);
    viewport()->setAutoFillBackground(false);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

void QLabStructureTableWgt::on_pushButtonCheck_clicked()
{
    showErrMsgSignal();
}

void QLabStructureTableWgt::showErrMsg(int errCode)
{
    QString title;
    if (errCode == 0)
        title = "Функции соответствуют варианту!";
    else
        title = "Функции не соответствуют варианту!";

    QMessageBox msg(errCode == 0 ? QMessageBox::Information : QMessageBox::Warning,
                    "Внимание!",
                    title,
                    QMessageBox::Cancel);
    msg.setButtonText(QMessageBox::Cancel, "&Закрыть");
    msg.exec();
}

void QLabStructureTableWgt::showErrMsg()
{
    if (ui->tableWidgetStructureTable->isOK())
        showErrMsg(0);
    else
        showErrMsg(1);
}



void QLabStructureTableWgt::showErrMsgSignal(int errCode)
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


void QStructureTableWgt::updateHeaders() {
    // Удаляем старые виджеты в диапазоне колонок для заголовков (например, с 9 по 14)
    // Или проще — пересоздать их, не дергая остальные части
    for (int j = 9; j < columnCount(); j++) {
        QWidget *w = cellWidget(1, j);
        if (w) {
            delete w;
            setCellWidget(1, j, nullptr);
        }
    }

    // Обновляем заголовки по текущему trigger_index
    switch (trigger_index) {
    case 0:
        for (int j = 9; j < columnCount(); j += 2) {
            auto headerR = new QStructureTableHeaderWgt(this);
            headerR->setHeaderText(QString("R<span style=\" vertical-align:sub;\">%1</span>").arg((15 - j)/2));
            setCellWidget(1, j, headerR);

            auto headerS = new QStructureTableHeaderWgt(this);
            headerS->setHeaderText(QString("S<span style=\" vertical-align:sub;\">%1</span>").arg((15 - j)/2));
            setCellWidget(1, j+1, headerS);
        }
        break;

    case 1:
        for (int j = 9; j < columnCount(); j += 2) {
            auto headerD1 = new QStructureTableHeaderWgt(this);
            headerD1->setHeaderText(QString("D<span style=\" vertical-align:sub;\">%1</span>").arg((15 - j)/2));
            setCellWidget(1, j, headerD1);

            auto headerD2 = new QStructureTableHeaderWgt(this);
            headerD2->setHeaderText(QString("D<span style=\" vertical-align:sub;\">%1</span>").arg((15 - j)/2));
            setCellWidget(1, j+1, headerD2);
        }
        break;

    case 2:
        for (int j = 9; j < columnCount(); j += 2) {
            auto headerT1 = new QStructureTableHeaderWgt(this);
            headerT1->setHeaderText(QString("T<span style=\" vertical-align:sub;\">%1</span>").arg((15 - j)/2));
            setCellWidget(1, j, headerT1);

            auto headerT2 = new QStructureTableHeaderWgt(this);
            headerT2->setHeaderText(QString("T<span style=\" vertical-align:sub;\">%1</span>").arg((15 - j)/2));
            setCellWidget(1, j+1, headerT2);
        }
        break;

    case 3:
        for (int j = 9; j < columnCount(); j += 2) {
            auto headerJ = new QStructureTableHeaderWgt(this);
            headerJ->setHeaderText(QString("J<span style=\" vertical-align:sub;\">%1</span>").arg((15 - j)/2));
            setCellWidget(1, j, headerJ);

            auto headerK = new QStructureTableHeaderWgt(this);
            headerK->setHeaderText(QString("K<span style=\" vertical-align:sub;\">%1</span>").arg((15 - j)/2));
            setCellWidget(1, j+1, headerK);
        }
        break;
    }
}

void QStructureTableWgt::setTriggerIndex(int newTrigger) {
    if (trigger_index != newTrigger) {
        trigger_index = newTrigger;
        updateHeaders();
        emit triggerIndexChanged(trigger_index);
    }
}

void QLabStructureTableWgt::showErrMsgSignal()
{

std::vector<std::pair<int,int>> result =getCellsNotInCheckRangeZero(ui->tableWidgetStructureTable,stdVectorZero);
     std::vector<std::pair<int,int>> result1 =getCellsNotInCheckRangeOne(ui->tableWidgetStructureTable,stdVectorOne);
     qDebug() << "заполненные ячейки" <<result1;
      qDebug() << "незаполненные ячейки" <<result;

     QVector<QVector<int>> cells = {{2,1},{2,2},{2,3},
                                     {3,1},{3,2},{3,3},
                                     {4,1},{4,2},{4,3},
                                     {5,1},{5,2},{5,3},
                                     {6,1},{6,2},{6,3},
                                     {7,1},{7,2},{7,3},
                                     {8,1},{8,2},{8,3},
                                     {9,1},{9,2},{9,3},

                                     {10,1},{10,2},{10,3},
                                     {11,1},{11,2},{11,3},
                                     {12,1},{12,2},{12,3},
                                     {13,1},{13,2},{13,3},
                                     {14,1},{14,2},{14,3},
                                     {15,1},{15,2},{15,3},
                                     {16,1},{16,2},{16,3},
                                     {17,1},{17,2},{17,3},
      };
     QVector<QString> expectedValues = { "0","0","0",
                                        "0","0","1",
                                        "0","1","0",
                                        "0","1","1",
                                        "1", "0", "0",
                                        "1", "0", "1",
                                        "1", "1", "0",
                                        "1", "1", "1",

                                        "0","0","0",
                                        "0","0","1",
                                        "0","1","0",
                                        "0","1","1",
                                        "1", "0", "0",
                                        "1", "0", "1",
                                        "1", "1", "0",
                                        "1", "1", "1"};






    if (ui->tableWidgetStructureTable->checkCells(cells,expectedValues)&&
         ui->tableWidgetStructureTable->checkTable(ui->tableWidgetStructureTable, stdVectorZero,result)&&
         ui->tableWidgetStructureTable->checkTable1(ui->tableWidgetStructureTable, stdVectorOne,result1)&&
          ui->tableWidgetStructureTable->checkOutput(ui->tableWidgetStructureTable)&&
         checkTriggers(ui->tableWidgetStructureTable))


    showErrMsgSignal(0); // всё верно

    else

    showErrMsgSignal(1); // есть ошибки

    //ui->tableWidgetStructureTable->clearTable();
}



void QLabStructureTableWgt::Convertation(QObject* obj)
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


    qDebug() << "Значение свойства1 'Zero':" << stdVectorZero;
    qDebug() << "Значение свойства1 'One':" << stdVectorOne;
    qDebug() << "Значение свойства1 'zero':" << obj->property("zero").toString();

}


bool QStructureTableWgt::checkTable(QTableWidget* table,const std::vector<int>& expectedTransitions,std::vector<std::pair<int,int>> result)
{

    int index = 1;
    int count1 = 1;
    for (int state = 4; state >=1 && count1 < expectedTransitions.size()-1; ++state) {
        for (int inputIdx = 2+expectedTransitions[0]; inputIdx >= 1 && count1 < expectedTransitions.size(); ++inputIdx) {
            // Предполагается, что таблица организована как:
            // Строки - состояния, столбцы - входные сигналы
            // или наоборот, подстроить по структуре вашей таблицы
            int row = inputIdx;
            int col = state; // или другой индекс, уточните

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

    for (const auto& cellPos : result) {
        int row = cellPos.first;
        int col = cellPos.second;
        QTableWidgetItem* item = table->item(row, col);
        if (!item) {
            qDebug() << "Пустая ячейка в" << row << col;
            return false;
        }
        bool ok;
        int cellValue = item->text().toInt(&ok);

        if (!ok) {
            qDebug() << "Некорректное число в" << row << col;
            return false;
        }
        // Проверка, что значение есть в expectedTransitions:
        if (std::find(expectedTransitions.begin(), expectedTransitions.end(), cellValue) == expectedTransitions.end())
        {
            qDebug() << "В ячейке" << row << col << "значение" << cellValue << "не соответствует ожидаемым.";
            return false;
        }
        if (cellValue==expectedTransitions.back()) {
            qDebug() << "произошло Зацикливание в " << row << col;
            return false;
        }
    }

    return true; // Все проверки прошли успешно

}

bool QStructureTableWgt::checkTable1(QTableWidget* table,
                                      const std::vector<int>& expectedTransitions1,
                                      std::vector<std::pair<int,int>> result1) {
    int index = 1;
    int count = 0;
    for (int state = 4; state >=1 && count < expectedTransitions1.size()-1 ; --state) {
        for (int inputIdx = 10+expectedTransitions1[0]; inputIdx >= 1 && count < expectedTransitions1.size()-1; --inputIdx) {
            // Предполагается, что таблица организована как:
            // Строки - состояния, столбцы - входные сигналы
            // или наоборот, подстроить по структуре вашей таблицы
            int row = inputIdx;
            int col = state; // или другой индекс, уточните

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

    for (const auto& cellPos : result1) {
        int row = cellPos.first;
        int col = cellPos.second;
        QTableWidgetItem* item = table->item(row, col);
        bool ok;
        int cellValue = item->text().toInt(&ok);
        if (!ok) {
            qDebug() << "Некорректное число в" << row << col;
            return false;
        }
        // Проверка, что значение есть в expectedTransitions:
        if (std::find(expectedTransitions1.begin(), expectedTransitions1.end(), cellValue) == expectedTransitions1.end()) {
            qDebug() << "В ячейке" << row << col << "значение" << cellValue << "не соответствует ожидаемым.";
            return false;
        }
         if (cellValue==expectedTransitions1.back()) {
             qDebug() << "произошло Зацикливание в " << row << col;
             return false;
         }
    }

    return true; // Все проверки прошли успешно
}




// Эта функция возвращает список ячеек таблицы, которые не входят в диапазон проверяемых ячеек
std::vector<std::pair<int,int>> QLabStructureTableWgt:: getCellsNotInCheckRangeZero(QTableWidget* table,
                                                                                 const std::vector<int>& expectedTransitions)
{
    std::vector<std::pair<int,int>> allCells;

    // Заполняем список всех ячеек таблицы
    for (int row = 2; row < 10; ++row) {
        for (int col = 4; col < 5; ++col) {
            allCells.emplace_back(row, col);
        }
    }
    qDebug()<<allCells<<"Razmer";

    // Определяем диапазон проверяемых строк и столбцов по вашему исходному коду
    // В вашем коде строки идёт от 4 до 1 (обратный цикл)
    int startRow = 2;
    int endRow = expectedTransitions.size();

    // Диапазон столбцов зависит от expectedTransitions[0]
    int startCol = 4;
    int endCol = expectedTransitions.size();

    // Удаляем из allCells те ячейки, которые участвуют в проверке
    int razmer=expectedTransitions.size();
    qDebug()<<razmer<<"Razmer2";

    for (int row = startRow; row <= endRow; ++row) {
        for (int col = startCol; col <= expectedTransitions[expectedTransitions.size() - 3]; ++col) {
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



std::vector<std::pair<int,int>> QLabStructureTableWgt:: getCellsNotInCheckRangeOne(QTableWidget* table,
                                                                                const std::vector<int>& expectedTransitions)
{

    std::vector<std::pair<int,int>> checkCells;
    // Определяем диапазон строк для проверки
    int startRow = 10 + expectedTransitions[0];
    int endRow = expectedTransitions.size();

    // Предположим, что диапазон столбцов — это от 4 до какого-то значения
    // В вашем примере диапазон по столбцам: от startCol до 1 (обратный порядок)
    int startCol = 4;
    int count=0;
    // В вашем коде внешний цикл идёт по столбцам от startCol до 1, в обратном порядке
    for (int col = startCol; col >= 4; --col) {
        // Идём по строкам с startRow до endRow
        for (int row = startRow; count <= endRow-2; --row) {
            // Проверяем, есть ли ячейка
            QTableWidgetItem* item = table->item(row, col);
            // Можно добавить дополнительные условия, например, проверку, что ячейка вообще существует
            checkCells.emplace_back(row, col); // добавляем ячейку для проверки
            count++;
        }
    }

    std::vector<std::pair<int, int>> nonMatchingPairs;
std::vector<std::pair<int,int>> vec2={{17,4},{16,4},{15,4},{14,4},{13,4},{12,4},{11,4},{10,4}};
    // Для вывода можно использовать qDebug или любой другой способ
qDebug() << vec2 << "вектор";
        for (const auto& pair2 : vec2) {
            bool matchFound = false;
            for (const auto& pair1 : checkCells) {
                if (pair2 == pair1) {
                    matchFound = true;
                    break;
                }
            }
            if (!matchFound) {
                    nonMatchingPairs.push_back(pair2);

            }
        }
        qDebug() << nonMatchingPairs << "значения";






    return nonMatchingPairs;
}




bool QStructureTableWgt::checkCells(const QVector<QVector<int>> &cells, const QVector<QString> &expectedValues)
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

bool QStructureTableWgt::checkOutput(QTableWidget* table)
{

    int startRow = 2; // первая строка
    int endRow = 17;  // последняя строка
    int col = 4;      // фиксированный столбец
    int offset = 1;

    // Карта: число -> его двоичное представление
    QMap<QString, QString> valueToBits = {
        {"0", "000"},
        {"1", "001"},
        {"2", "010"},
        {"3", "011"},
        {"4", "100"},
        {"5", "101"},
        {"6", "110"},
        {"7", "111"}
    };

    // Перебираем все строки с 2 по 17 включительно
    for (int row = startRow; row <= endRow; ++row)
    {
        QTableWidgetItem *item = table->item(row, col);
        if (!item || !valueToBits.contains(item->text()))
        {
            return false; // значение не в диапазоне 1-7
        }

        QString bits = valueToBits[item->text()];

        // Проверяем соседние ячейки на битовые значения
        for (int i = 0; i < bits.size(); ++i)
        {
            int checkCol = col + offset + i;
            QTableWidgetItem *checkItem = table->item(row, checkCol);
            if (!checkItem || checkItem->text() != QString(bits[i]))
            {
                return false; // несоответствие биту
            }
        }
    }
    return true; // все строки прошли проверку
}


bool QLabStructureTableWgt:: checkTriggers (QTableWidget* table)
{


    int startCol = 1; // начиная с колонки 1
    int endCol = 3;   // до 3 включительно, предположим
    for (int col = startCol; col <= endCol; ++col) {
        // Идём по строкам с startRow до endRow
        for (int row = 2; row < table->rowCount(); ++row) {
            // Проверяем, есть ли ячейка
            QTableWidgetItem* itemq = table->item(row, col);
            QTableWidgetItem* itemqnext = table->item(row, col+4);
            QTableWidgetItem* itemresult = table->item(row, col+8);
            if (itemq && itemqnext && itemresult)
            {
                QString val1 = itemq->text();
                QString val2 = itemqnext->text();
                QString resultVal = itemresult->text();

                if (val1 != val2)
                {
                    // Если значения не равны, и результат '1', то можно реагировать
                    if (resultVal != "1")
                    {
                        // Ваше действие или логика
                        // Например, отметим, что критерий выполнен:
                        return false;
                    }
                }
            }
        }
    }

    return true;
}
