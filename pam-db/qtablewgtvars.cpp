#include "qtablewgtvars.h"
#include <QDebug>
#include <QComboBox>
#include <QItemDelegate>
#include <QPainter>

QTableWgtVars::QTableWgtVars(QWidget *parent) : QTableWidget(parent)
{
    QStringList headers;
    headers << "0" << "1" << "Триггер" << "Базис";
    setColumnCount(4);
    setHorizontalHeaderLabels(headers);
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void QTableWgtVars::addVar(QObject *obj)
{
    int newRow = currentRow() + 1;
    if (rowCount() != newRow)
        fInsertedRow = newRow;
    insertRow(newRow);

    QString zero = "";
    QString one = "";

    if (obj != nullptr) {
        QVariant propZero = obj->property("zero");
        if (propZero.isValid() && !propZero.toString().isEmpty()) {
            zero = propZero.toString();
        }

        QVariant propOne = obj->property("one");
        if (propOne.isValid() && !propOne.toString().isEmpty()) {
            one = propOne.toString();
        }
    }

    QString basis = obj->property("basis").toString();
    QString trigger = obj->property("trigger").toString();

//    qDebug() << "addVar" << zero << one << basis << trigger;

    this->addRow(newRow, 0, zero, true);
    this->addRow(newRow, 1, one, true);
    this->addRow(newRow, 2, trigger, false);
    this->addRow(newRow, 3, basis, false);

    setCurrentItem(item(newRow, 0));
}

void QTableWgtVars::addRow(int row, int col, QString elem, bool edit)
{
    if (edit){
        setItem(row, col, new QTableWidgetItem(elem.trimmed()));
        item(row, col)->setTextAlignment(Qt::AlignCenter);
    }else{

        QComboBox* comboBox = new QComboBox();
        if (col == 2){
            comboBox->addItem("RS");
            comboBox->addItem("D");
            comboBox->addItem("T");
            comboBox->addItem("JK");
        }else if (col == 3){
            comboBox->addItem("Буля");
            comboBox->addItem("Шеффера");
            comboBox->addItem("Пирса");
        }

        int defaultIndex = comboBox->findText(elem);

        if (defaultIndex != -1) {
            comboBox->setCurrentIndex(defaultIndex);
        }

        connect(comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
                    [=](int index) {
                        this->comboBoxChanged(row, col, index);
                    });
        this->comboBoxChanged(row, col, comboBox->currentIndex());

        setCellWidget(row, col, comboBox);
    }
}

void QTableWgtVars::delVar()
{
    if (0 < selectedItems().count()) {
        int currRow = -1;
        if (currentRow() == (rowCount() - 1))
            currRow = currentRow() - 1;
        else
            currRow = currentRow();
       fDB->delVar(currentRow());
       removeRow(currentRow());
       setCurrentItem(item(currRow, 0));
    }
}

void QTableWgtVars::upVar()
{
    int currentRowIndex = currentRow();
    if (currentRowIndex > 0) {
        int previousRowIndex = currentRowIndex - 1;

        // Проходим по каждой колонке
        for (int col = 0; col < columnCount(); ++col) {

            // Проверяем, является ли текущий элемент QComboBox
            if (qobject_cast<QComboBox*>(cellWidget(currentRowIndex, col))){

                // Если текущий элемент - QComboBox, то нужно установить его в предыдущий QComboBox
                QComboBox* currentComboBox = qobject_cast<QComboBox*>(cellWidget(currentRowIndex, col));
                QComboBox* previousComboBox = qobject_cast<QComboBox*>(cellWidget(previousRowIndex, col));

                int currentConboBoxIndex = currentComboBox->currentIndex();
                int previousConboBoxIndex = previousComboBox->currentIndex();

                previousComboBox->setCurrentIndex(currentConboBoxIndex);
                currentComboBox->setCurrentIndex(previousConboBoxIndex);
            } else {

                // Иначе, устанавливаем текущий элемент как QTableWidgetItem
                QTableWidgetItem* currentItem = takeItem(currentRowIndex, col);
                QTableWidgetItem* previousItem = takeItem(previousRowIndex, col);

                setItem(currentRowIndex, col, previousItem);
                setItem(previousRowIndex, col, currentItem);
            }

        }
        // Обновляем текущий выбранный элемент
        setCurrentCell(previousRowIndex, currentColumn());
    }
}

void QTableWgtVars::downVar()
{
    int currentRowIndex = currentRow();
    if (currentRowIndex < rowCount() - 1) {
        int nextRowIndex = currentRowIndex + 1;

        // Проходим по каждой колонке
        for (int col = 0; col < columnCount(); ++col) {

            // Проверяем, является ли текущий элемент QComboBox
            if (qobject_cast<QComboBox*>(cellWidget(currentRowIndex, col))){

                // Если текущий элемент - QComboBox, то нужно установить его в предыдущий QComboBox
                QComboBox* currentComboBox = qobject_cast<QComboBox*>(cellWidget(currentRowIndex, col));
                QComboBox* nextComboBox = qobject_cast<QComboBox*>(cellWidget(nextRowIndex, col));

                int currentComboBoxIndex = currentComboBox->currentIndex();
                int nextComboBoxIndex = nextComboBox->currentIndex();

                nextComboBox->setCurrentIndex(currentComboBoxIndex);
                currentComboBox->setCurrentIndex(nextComboBoxIndex);

            } else {

                // Иначе, устанавливаем текущий элемент как QTableWidgetItem
                QTableWidgetItem* currentItem = takeItem(currentRowIndex, col);
                QTableWidgetItem* previousItem = takeItem(nextRowIndex, col);

                setItem(currentRowIndex, col, previousItem);
                setItem(nextRowIndex, col, currentItem);
            }
        }
        // Обновляем текущий выбранный элемент
        setCurrentCell(nextRowIndex, currentColumn());
    }
}


void QTableWgtVars::connectDB(QLabDataBase *db)
{
    if (0 != db) {
        fDB = db;
        connect(this, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(tableWidgetItemChanged(QTableWidgetItem*)));
        connect(fDB, SIGNAL(varLoaded(int)), this, SLOT(varLoad(int)));
        connect(fDB, SIGNAL(dbOpened()), this, SLOT(clear()));
    }
}

void QTableWgtVars::comboBoxChanged(int row, int col, int index)
{
    QString strIndex = QString::number(index);
    this->fSyncDB(row, col, strIndex);

}

void QTableWgtVars::tableWidgetItemChanged(QTableWidgetItem *elem)
{
   this->fSyncDB(row(elem), column(elem), elem->text());
}

void QTableWgtVars::fSyncDB(int row, int col, QString string)
{
    fDB->addVar(row, col, string);
}

void QTableWgtVars::varLoad(int row){
    QObject *obj = fDB->getVar(row);

    int newRow = currentRow() + 1;
    if (rowCount() != newRow)
        fInsertedRow = newRow;
    insertRow(newRow);

    setItem(row, 0, new QTableWidgetItem(obj->property("zero").toString()));
    item(row, 0)->setTextAlignment(Qt::AlignCenter);

    setItem(row, 1, new QTableWidgetItem(obj->property("one").toString()));
    item(row, 1)->setTextAlignment(Qt::AlignCenter);

    QComboBox* comboBoxT = new QComboBox();
    comboBoxT->addItem("RS");
    comboBoxT->addItem("D");
    comboBoxT->addItem("T");
    comboBoxT->addItem("JK");
    comboBoxT->setCurrentIndex(obj->property("trigger").toInt());
    connect(comboBoxT, QOverload<int>::of(&QComboBox::currentIndexChanged),
                [=](int index) {
                    this->comboBoxChanged(row, 2, index);
                });
    setCellWidget(row, 2, comboBoxT);

    QComboBox* comboBoxB = new QComboBox();
    comboBoxB->addItem("Буля");
    comboBoxB->addItem("Шеффера");
    comboBoxB->addItem("Пирса");
    comboBoxB->setCurrentIndex(obj->property("basis").toInt());
    connect(comboBoxB, QOverload<int>::of(&QComboBox::currentIndexChanged),
                [=](int index) {
                    this->comboBoxChanged(row, 3, index);
                });
    setCellWidget(row, 3, comboBoxB);

    setCurrentItem(item(newRow, 0));
}

void QTableWgtVars::resizeEvent(QResizeEvent *event)
{
    if (event->size() != event->oldSize()) {
        if (verticalScrollBar()->isVisible())
            setColumnWidth(0,width() - verticalHeader()->width() - verticalScrollBar()->width());
        else
            setColumnWidth(0,width() - verticalHeader()->width());
    }
	QTableWidget::resizeEvent(event);
}
