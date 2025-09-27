#include "qlabcarnocardwgt.h"
#include "ui_qlabcarnocardwgt.h"

class CustomHeaderItem : public QWidget
{
public:
    CustomHeaderItem(const QString &text, QWidget *parent = nullptr) : QWidget(parent)
    {
        QLabel *label = new QLabel(this);
        label->setText(text);
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet("QLabel { font-size: 16px; background-color: #a0a0a4; }");
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(label);
    }
};

QLabCarnoCardWgt::QLabCarnoCardWgt(QWidget *parent) :
	QWidget(parent),
	ui(new Ui::QLabCarnoCardWgt)
{
	ui->setupUi(this);

	connect(ui->tableWidgetTermsLst, SIGNAL(termsListIsEmpty()), ui->widgetTermEdit, SLOT(unblock()));
	connect(ui->tableWidgetTermsLst, SIGNAL(termSelected(int)), this, SLOT(showCover(int)));

	ui->pushButtonAddTerm->setMinimumHeight(ui->widgetTermEdit->maximumHeight() / 2 - 6);
	ui->pushButtonDelTerm->setMinimumHeight(ui->widgetTermEdit->maximumHeight() / 2 - 6);

	ui->textBrowserResult->setMaximumHeight(QFontMetrics(ui->textBrowserResult->font()).height() + 12);
	ui->textBrowserResult->setMinimumHeight(ui->textBrowserResult->maximumHeight());

	ui->groupBoxResult->setMaximumHeight(ui->textBrowserResult->maximumHeight() + 35);
	ui->groupBoxResult->setMinimumHeight(ui->groupBoxResult->maximumHeight());
	ui->pushButtonCheckResult->setMinimumHeight(ui->textBrowserResult->maximumHeight());

    ui->tableWidgetFuncPreview->setRowCount(18);
    ui->tableWidgetFuncPreview->setColumnCount(5);

    ui->tableWidgetFuncPreview->setSpan(0, 0, 1, 3); // объединяем ячейки для заголовка "Исходное состояние"
    ui->tableWidgetFuncPreview->setItem(0, 0, new QTableWidgetItem("Исх. сост."));
    ui->tableWidgetFuncPreview->item(0, 0)->setTextAlignment(Qt::AlignCenter);
    ui->tableWidgetFuncPreview->item(0, 0)->setBackground(Qt::gray);

    for (int i = 0; i < 4; i++) {
        ui->tableWidgetFuncPreview->setItem(1, i, new QTableWidgetItem(QString("Q%1").arg(3-i)));
        ui->tableWidgetFuncPreview->item(1, i)->setTextAlignment(Qt::AlignCenter);
        ui->tableWidgetFuncPreview->item(1, i)->setBackground(Qt::gray);
    }

    ui->tableWidgetFuncPreview->setSpan(0, 3, 2, 1); // объединяем ячейки для заголовка "Входной сигнал Х"
    ui->tableWidgetFuncPreview->setItem(0, 3, new QTableWidgetItem("Вх. сигн. Х."));
    ui->tableWidgetFuncPreview->item(0, 3)->setTextAlignment(Qt::AlignCenter);
    ui->tableWidgetFuncPreview->item(0, 3)->setBackground(Qt::gray);

    ui->tableWidgetFuncPreview->setSpan(0, 4, 2, 1); // объединяем ячейки для заголовка "J3"
    ui->tableWidgetFuncPreview->setItem(0, 4, new QTableWidgetItem("J3"));
    ui->tableWidgetFuncPreview->item(0, 4)->setTextAlignment(Qt::AlignCenter);
    ui->tableWidgetFuncPreview->item(0, 4)->setBackground(Qt::gray);



    for (int i = 0; i < ui->tableWidgetFuncPreview->columnCount(); i++) {
        ui->tableWidgetFuncPreview->setColumnWidth(i, ui->tableWidgetFuncPreview->rowHeight(0));
    }

    ui->groupBoxBasisEdit->setMaximumHeight(ui->widgetBasisEdit->maximumHeight() + 35);
    ui->groupBoxBasisEdit->setMinimumHeight(ui->groupBoxBasisEdit->maximumHeight());

    connect(ui->widgetBasisEdit, SIGNAL(edited()), this, SLOT(basisEdited()));
    connect(ui->tableWidgetCardCarno, SIGNAL(dataEdited()), this, SIGNAL(dataEdited()));
    connect(ui->widgetBasisEdit, SIGNAL(showErrMsg(int)), this, SLOT(showErrMsg(int)));

    ui->pushButtonCheckBasis->setMinimumHeight(ui->widgetBasisEdit->minimumHeight());
}

QLabCarnoCardWgt::~QLabCarnoCardWgt()
{
	delete ui;
}

void QLabCarnoCardWgt::setFuncNum(int funcNum)
{
	currentFuncNum = funcNum;

	QString funcChar;
	switch (currentFuncNum) {
		case 0:
			funcChar = "a";
			break;
		case 1:
			funcChar = "b";
			break;
		case 2:
			funcChar = "c";
			break;
		case 3:
			funcChar = "d";
			break;
		case 4:
			funcChar = "e";
			break;
		case 5:
			funcChar = "f";
			break;
		case 6:
			funcChar = "g";
			break;
	}

	QCarnoTextWgt* hItem = new QCarnoTextWgt;
	hItem->setHeaderText("f<span style=\" vertical-align:sub;\">" + funcChar + "</span>");
	ui->tableWidgetFuncPreview->setCellWidget(0, 1, hItem);
}

bool QLabCarnoCardWgt::isOK()
{
//	if (ui->tableWidgetCardCarno->isOK() && (isResultTested && resultTestCode == 10) &&
//			(isBasisTested && (basisTestCode == 14 || basisTestCode == 15)))
		return true;
//	else
//		return false;
}


void QLabCarnoCardWgt::showCover(int row)
{
	disconnect(ui->tableWidgetCardCarno, SIGNAL(itemSelectionChanged()), ui->tableWidgetTermsLst, SLOT(clearSelection()));

	if (row >= 0) {
		ui->tableWidgetCardCarno->showCover(userCovers[row]);
		currentTerm = row;
	} else {
		ui->tableWidgetCardCarno->clearSelection();
		currentTerm = -1;
	}

	connect(ui->tableWidgetCardCarno, SIGNAL(itemSelectionChanged()), ui->tableWidgetTermsLst, SLOT(clearSelection()));
}

void QLabCarnoCardWgt::updateResult()
{
	QString opS, opN;
	if (currentForm == 1) {
		opS = "*";
		opN = "&#183;";
	} else
		opS = opN = "+";

	resultS = "";
	resultN = "";
	for (int i = 0; i < userSTerms.count(); i++) {
		resultS += opS + "(" + userSTerms[i] + ")";
		resultN += opN + "(" + userNTerms[i] + ")";
	}

	resultS.remove(0, 1);

	if (opN == "+")
		resultN.remove(0, 1);
	else
		resultN.remove(0, 6);

	ui->textBrowserResult->setResultText(resultN);

	destroyExpTree(resultExp);
	resultExp = 0;

	isResultTested = false;
	isBasisTested = false;
}

void QLabCarnoCardWgt::basisEdited()
{
	isBasisTested = false;
	dataEdited();
}

void QLabCarnoCardWgt::saveData(QFileWorker* stream)
{
	for (int i = 1; i < ui->tableWidgetFuncPreview->rowCount(); i++)
		stream->setStr(ui->tableWidgetFuncPreview->item(i, 1)->text());

	ui->tableWidgetCardCarno->saveData(stream);
	ui->widgetBasisEdit->saveData(stream);

	stream->setStr(currentFunc);
	stream->setInt(currentFuncNum);
	stream->setInt(currentForm);
	stream->setInt(currentTerm);

	stream->setInt(userCovers.count());
	for (int i = 0; i < userCovers.count(); i++)
		stream->setStr(userCovers[i]);

	stream->setInt(userSTerms.count());
	for (int i = 0; i < userSTerms.count(); i++)
		stream->setStr(userSTerms[i]);

	stream->setInt(userNTerms.count());
	for (int i = 0; i < userNTerms.count(); i++)
		stream->setStr(userNTerms[i]);

	stream->setInt(algmTermsD.size());
	for (int i = 0; i < algmTermsD.size(); i++) {
		stream->setInt(algmTermsD[i].size());
		for (int j = 0; j < algmTermsD[i].size(); j++)
			stream->setStr(QString::fromStdString(algmTermsD[i][j]));
	}

	stream->setInt(algmTermsK.size());
	for (int i = 0; i < algmTermsK.size(); i++) {
		stream->setInt(algmTermsK[i].size());
		for (int j = 0; j < algmTermsK[i].size(); j++)
			stream->setStr(QString::fromStdString(algmTermsK[i][j]));
	}

	stream->setStr(resultS);
	stream->setStr(resultN);

	stream->setInt(isResultTested);
	stream->setInt(resultTestCode);

	stream->setInt(isBasisTested);
	stream->setInt(basisTestCode);
}

void QLabCarnoCardWgt::openData(QFileWorker* stream)
{
	for (int i = 1; i < ui->tableWidgetFuncPreview->rowCount(); i++) {
		ui->tableWidgetFuncPreview->item(i, 1)->setText(stream->getStr());
		ui->tableWidgetFuncPreview->item(i, 1)->setTextAlignment(Qt::AlignCenter);
	}

	ui->tableWidgetCardCarno->openData(stream);
	ui->widgetBasisEdit->openData(stream);

	currentFunc = stream->getStr();
	currentFuncNum = stream->getInt();
	currentForm = stream->getInt();
	currentTerm = stream->getInt();

	userCovers.resize(stream->getInt());
	for (int i = 0; i < userCovers.count(); i++)
		userCovers[i] = stream->getStr();

	userSTerms.resize(stream->getInt());
	for (int i = 0; i < userSTerms.count(); i++)
		userSTerms[i] = stream->getStr();

	userNTerms.resize(stream->getInt());
	for (int i = 0; i < userNTerms.count(); i++) {
		userNTerms[i] = stream->getStr();
		ui->tableWidgetTermsLst->addTerm(userNTerms[i]);
	}

	algmTermsD.resize(stream->getInt());
	for (int i = 0; i < algmTermsD.size(); i++) {
		algmTermsD[i].resize(stream->getInt());
		for (int j = 0; j < algmTermsD[i].size(); j++)
			algmTermsD[i][j] = stream->getStr().toStdString();
	}

	algmTermsK.resize(stream->getInt());
	for (int i = 0; i < algmTermsK.size(); i++) {
		algmTermsK[i].resize(stream->getInt());
		for (int j = 0; j < algmTermsK[i].size(); j++)
			algmTermsK[i][j] = stream->getStr().toStdString();
	}

	ui->tableWidgetTermsLst->selectTerm(currentTerm);
	if (currentForm != 0)
		ui->widgetTermEdit->block(currentForm);

	resultS = stream->getStr();
	resultN = stream->getStr();

	ui->textBrowserResult->setResultText(resultN);

	isResultTested = stream->getInt();
	resultTestCode = stream->getInt();

	isBasisTested = stream->getInt();
	basisTestCode = stream->getInt();

	//minimizeFunc();
}

QCarnoTextWgt::QCarnoTextWgt(QWidget *parent) : QTextBrowser(parent)
{
	setText("");
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    setFrameStyle(QFrame::NoFrame); // Убираем рамку
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // Убираем горизонтальную прокрутку
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // Убираем вертикальную прокрутку
}

void QCarnoTextWgt::setTermText(QString text)
{
	setHtml(text);
	setAlignment(Qt::AlignCenter);

	setFrameStyle(QFrame::NoFrame);
	viewport()->setAutoFillBackground(false);

	iamATerm = true;
}

void QCarnoTextWgt::setResultText(QString text)
{
	setHtml(text);
	setAlignment(Qt::AlignCenter);
}

void QCarnoTextWgt::setHeaderText(QString text)
{
    QString html = QString("<div style='text-align: center; margin: 0px; padding: 0px;'>%1</div>").arg(text);
    setHtml(html);
	setAlignment(Qt::AlignCenter);
	setFrameStyle(QFrame::NoFrame);
	viewport()->setAutoFillBackground(false);
}

void QCarnoTextWgt::setRow(int row)
{
	iamInRow = row;
}

void QCarnoTextWgt::mousePressEvent(QMouseEvent *e)
{
	if (e->button() == Qt::LeftButton)
		if (iamATerm && iamInRow != -1)
			iamSelectedInRow(iamInRow);
}

QCarnoCardWgt::QCarnoCardWgt(QWidget *parent) : QTableWidget(parent)
{
	setColumnCount(6);
	setRowCount(6);

    QTableWidgetItem *header;



    setHeaderItem(1, 0, "Q<span style=\" vertical-align:sub;\">1</span>");
    setHeaderItem(2, 0, "Q<span style=\" vertical-align:sub;\">1</span>");
    setHeaderItem(3, 0, "<div style=\"text-decoration: overline;\">Q</div><span style=\" vertical-align:sub;\">1</span></div>");
    setHeaderItem(4, 0, "<div style=\"text-decoration: overline;\">Q</div><span style=\" vertical-align:sub;\">1</span></div>");

    setHeaderItem(0, 1, "Q<span style=\" vertical-align:sub;\">2</span>");
    setHeaderItem(0, 2, "Q<span style=\" vertical-align:sub;\">2</span>");
    setHeaderItem(0, 3, "<div style=\"text-decoration: overline;\">Q</div><span style=\" vertical-align:sub;\">2</span></div>");
    setHeaderItem(0, 4, "<div style=\"text-decoration: overline;\">Q</div><span style=\" vertical-align:sub;\">2</span></div>");

    setHeaderItem(5, 1, "<div style=\"text-decoration: overline;\">x</div>");
    setHeaderItem(5, 2, "x");
    setHeaderItem(5, 3, "x");
    setHeaderItem(5, 4, "<div style=\"text-decoration: overline;\">x</div>");

    setHeaderItem(1, 5, "<div style=\"text-decoration: overline;\">Q</div><span style=\" vertical-align:sub;\">3</span>");
    setHeaderItem(2, 5, "Q<span style=\" vertical-align:sub;\">3</span>");
    setHeaderItem(3, 5, "Q<span style=\" vertical-align:sub;\">3</span>");
    setHeaderItem(4, 5, "<div style=\"text-decoration: overline;\">Q</div><span style=\" vertical-align:sub;\">3</span>");

    for (int i = 0; i < columnCount(); i++)
        setColumnWidth(i, 30);

	QTableWidgetItem *nItem;
    for (int i = 1; i < rowCount() - 1; i++){
        for (int j = 1; j < columnCount() - 1; j++) {
            nItem = new QTableWidgetItem("0");
            nItem->setTextAlignment(Qt::AlignCenter);
            setItem(i, j, nItem);
        }
    }

	connect(this, SIGNAL(itemDoubleClicked(QTableWidgetItem*)), this, SLOT(clickedTableItem(QTableWidgetItem*)));
}

QString QCarnoCardWgt::getCover()
{
	return cover;
}

bool QCarnoCardWgt::isCoverOK(int form)
{
	cover = "";

	QString digit;
	if (form == -1)
		digit = "1";
	else if (form == 1)
		digit = "0";

	QList<QTableWidgetItem*> items = selectedItems();
	for (int i = 0; i < items.size(); i++)
		if (items[i]->row() > 0 && items[i]->row() < 5 &&
			items[i]->column() > 0 && items[i]->column() < 5) {
			if (items[i]->text() != digit)
				if (items[i]->text() != "*")
					return false;
			cover += QString::number(items[i]->row() - 1) + QString::number(items[i]->column() - 1);
		} else
			return false;

	QString left;
	QString right;
	for (int i = 0; i < cover.size() - 2; i += 2)
		for (int j = i + 2; j < cover.size(); j += 2) {
			left[0] = cover[i];
			left[1] = cover[i + 1];
			right[0] = cover[j];
			right[1] = cover[j + 1];
			if (left.toInt() > right.toInt()) {
				cover[i] = right[0];
				cover[i + 1] = right[1];
				cover[j] = left[0];
				cover[j + 1] = left[1];
			}
		}

	if (cover.size() > 0) {
		QVector<int> c;
		c.resize(cover.size());
		for (int i = 0; i < cover.size(); i++)
			c[i] = cover[i].digitValue();
		if (c.size() == 2) {
			return true;
		}
		if (c.size() == 4) {
			if ((c[0] == c[2] && c[1] == c[3] - 1) ||
				(c[0] == c[2] - 1 && c[1] == c[3]) ||
				(c[0] == c[2] && c[1] == c[3] - 3) ||
				(c[0] == c[2] - 3 && c[1] == c[3])) {
				return true;
			} else
				return false;
		}
		if (c.size() == 8) {
			if ((c[0] == c[2] && c[0] == c[4] && c[0] == c[6] && c[1] == c[3] - 1 && c[1] == c[5] - 2 && c[1] == c[7] - 3) ||
				(c[0] == c[2] - 1 && c[0] == c[4] - 2 && c[0] == c[6] - 3 && c[1] == c[3] && c[1] == c[5] && c[1] == c[7]) ||
				(c[0] == c[2] && c[0] == c[4] - 1 && c[0] == c[6] - 1 && c[1] == c[3] - 1 && c[1] == c[5] && c[1] == c[7] - 1) ||
				(c[0] == c[2] && c[0] == c[4] - 1 && c[0] == c[6] - 1 && c[1] == c[3] - 3 && c[1] == c[5] && c[1] == c[7] - 3) ||
				(c[0] == c[2] && c[0] == c[4] - 3 && c[0] == c[6] - 3 && c[1] == c[3] - 1 && c[1] == c[5] && c[1] == c[7] - 1) ||
				(c[0] == c[2] && c[0] == c[4] - 3 && c[0] == c[6] - 3 && c[1] == c[3] - 3 && c[1] == c[5] && c[1] == c[7] - 3)) {
				return true;
			} else
				return false;
		}
		if (c.size() == 16) {
			if ((c[0] == c[2] && c[0] == c[4] && c[0] == c[6] && c[1] == c[3] - 1 && c[1] == c[5] - 2 && c[1] == c[7] - 3 &&
				 c[0] == c[8] - 3 && c[0] == c[10] - 3 && c[0] == c[12] - 3 && c[0] == c[14] - 3 &&
				 c[1] == c[9] && c[1] == c[11] - 1 && c[1] == c[13] - 2 && c[1] == c[15] - 3) ||
				(c[0] == c[2] && c[0] == c[4] && c[0] == c[6] && c[1] == c[3] - 1 && c[1] == c[5] - 2 && c[1] == c[7] - 3 &&
				 c[0] == c[8] - 1 && c[0] == c[10] - 1 && c[0] == c[12] - 1 && c[0] == c[14] - 1 &&
				 c[1] == c[9] && c[1] == c[11] - 1 && c[1] == c[13] - 2 && c[1] == c[15] - 3) ||
				(c[0] == c[2] && c[0] == c[4] - 1 && c[0] == c[6] - 1 && c[1] == c[3] - 3 && c[1] == c[5] && c[1] == c[7] - 3 &&
				 c[0] == c[8] - 2 && c[0] == c[10] - 2 && c[0] == c[12] - 3 && c[0] == c[14] - 3 &&
				 c[1] == c[9] && c[1] == c[11] - 3 && c[1] == c[13] && c[1] == c[15] - 3) ||
				(c[0] == c[2] && c[0] == c[4] - 1 && c[0] == c[6] - 1 && c[1] == c[3] - 1 && c[1] == c[5] && c[1] == c[7] - 1 &&
				 c[0] == c[8] - 2 && c[0] == c[10] - 2 && c[0] == c[12] - 3 && c[0] == c[14] - 3 &&
				 c[1] == c[9] && c[1] == c[11] - 1 && c[1] == c[13] && c[1] == c[15] - 1)) {
				return true;
			} else
				return false;
		}
		return false;
	} else
		return false;
}

bool QCarnoCardWgt::isOK()
{
//	if (!isTested) {
//		isTested = true;
//		for (int i = 0; i < 4; i++)
//			for (int j = 0; j < 4; j++)
//				if (item(i + 1, j + 1)->text()[0] != currentFunc[initCellNums[i][j]]) {
//					testResult = false;
//					return testResult;
//				};
//		testResult = true;
//	}

//	return testResult;

    return true;
}

void QCarnoCardWgt::saveData(QFileWorker* stream)
{
	stream->setStr(currentFunc);
	for (int i = 1; i < 5; i++)
		for (int j = 1; j < 5; j++)
			stream->setStr(item(i, j)->text());
}

void QCarnoCardWgt::openData(QFileWorker* stream)
{
	currentFunc = stream->getStr();
	for (int i = 1; i < 5; i++)
		for (int j = 1; j < 5; j++) {
			item(i, j)->setText(stream->getStr());
			item(i, j)->setTextAlignment(Qt::AlignCenter);
		}
}

void QCarnoCardWgt::setFunc(QString func)
{
	currentFunc = func;
}

void QCarnoCardWgt::setExample(bool state)
{
	isExample = state;
	if (isExample) {
		for (int i = 1; i < rowCount() - 1; i++)
			for (int j = 1; j < columnCount() - 1; j++) {
				item(i, j)->setText(QString::number(initCellNums[i - 1][j - 1]));
				item(i, j)->setTextAlignment(Qt::AlignCenter);
			}
	} else {
		for (int i = 1; i < rowCount() - 1; i++)
			for (int j = 1; j < columnCount() - 1; j++) {
				item(i, j)->setText("0");
				item(i, j)->setTextAlignment(Qt::AlignCenter);
			}
	}
}

void QCarnoCardWgt::showCover(QString cover)
{
	clearSelection();

	for (int i = 0; i < cover.size() - 1; i += 2)
		item(cover[i].digitValue() + 1, cover[i + 1].digitValue() + 1)->setSelected(true);
}

void QCarnoCardWgt::setHeaderItem(int row, int column, QString text)
{
//    setItem(row, column, new QTableWidgetItem);
//	item(row, column)->setBackground(Qt::gray);

//    QCarnoTextWgt *hItem = new QCarnoTextWgt;
//    hItem->setHeaderText(text);

    CustomHeaderItem *hItem = new CustomHeaderItem(QString(text));

    setCellWidget(row, column, hItem);
}

void QCarnoCardWgt::keyPressEvent(QKeyEvent *event)
{
	int row = currentRow();
	int column = currentColumn();
		switch (event->key()) {
			case Qt::Key_Up:
				if (1 < row) {
					row--;
				} else {
					row = rowCount() - 2;
				}
				if (column == 0)
					column = 1;
				else if (column == 5)
					column = 4;
				setCurrentCell(row, column);
				break;
			case Qt::Key_Left:
				if (row > 1) {
					if (column > 1) {
						column--;
					} else {
						row--;
						column = columnCount() - 2;
					}
				} else if (row == 1) {
					if (column > 1) {
						column--;
					} else {
						row = rowCount() - 2;
						column = columnCount() - 2;
					}
				} else if (column > 1) {
					column--;
					row = 1;
				} else {
					row = rowCount() - 2;
					column = columnCount() - 2;
				}
				if (row == 5)
					row = 4;
				setCurrentCell(row, column);
				break;
			case Qt::Key_Right:
				if (columnCount() - 1 > (column + 1)) {
					column++;
				} else if (rowCount() - 1 > (row + 1)) {
					row++;
					column = 1;
				} else {
					row = 1;
					column = 1;
				}
				if (row == 0)
					row = 1;
				else if (row == 5)
					row = 4;
				setCurrentCell(row, column);
				break;
			case Qt::Key_Down:
				if (rowCount() - 1 > (row + 1)) {
					row++;
				} else {
					row = 1;
				}
				if (column == 0)
					column = 1;
				else if (column == 5)
					column = 4;
				setCurrentCell(row, column);
				break;
			case Qt::Key_Return:
				if (row > 0 && column > 0)
					toggleTableItem(row, column);
				break;
			case Qt::Key_Space:
				if (row > 0 && column > 0)
					toggleTableItem(row, column);
				break;
			case Qt::Key_Delete:
				if (row > 0 && column > 0)
					deleteTableItem(row, column);
				break;
		}
}

void QCarnoCardWgt::toggleTableItem(int row, int column)
{
	if (!isExample){
		if ((row > 0 && column > 0) && (row < rowCount() - 1 && column < columnCount() - 1)) {
			if (item(row, column)->text() == "0")
				item(row, column)->setText("1");
			else if (item(row, column)->text() == "1") {
					item(row, column)->setText("*");
			} else
				item(row, column)->setText("0");
			isTested = false;
			dataEdited();
		}
	}
}

void QCarnoCardWgt::deleteTableItem(int row, int column)
{
	if (!isExample) {
		item(row, column)->setText("0");
		isTested = false;
		dataEdited();
	}
}


void QCarnoCardWgt::clickedTableItem(QTableWidgetItem *item)
{
	toggleTableItem(item->row(), item->column());
}

void QLabCarnoCardWgt::on_pushButtonAddTerm_clicked()
{
//	if (ui->tableWidgetCardCarno->isOK()) {
//		if (ui->widgetTermEdit->isTermOK()) {
//			if (ui->tableWidgetCardCarno->isCoverOK(ui->widgetTermEdit->getTermForm())) {
//				int form = ui->widgetTermEdit->getTermForm();
//				if (isCoverAndTermOK(ui->tableWidgetCardCarno->getCover(), ui->widgetTermEdit->getSTerm(), form)) {
//					if (isUserTermUnique(ui->widgetTermEdit->getSTerm())) {

                        userSTerms.append(ui->widgetTermEdit->getSTerm());
                        userNTerms.append(ui->widgetTermEdit->getNTerm());
                        userCovers.append(ui->tableWidgetCardCarno->getCover());
                        currentForm = ui->widgetTermEdit->getTermForm();

                        ui->widgetTermEdit->block();
                        ui->tableWidgetTermsLst->addTerm(userNTerms.back());
                        ui->tableWidgetTermsLst->selectTerm(ui->tableWidgetTermsLst->rowCount() - 1);
                        ui->widgetTermEdit->clear();

//						updateResult();
//						dataEdited();
//					} else
//						showErrMsg(3);
//				} else
//					showErrMsg(4);
//			} else
//				showErrMsg(5);
//		} else
//			showErrMsg(6);
//	} else
//		showErrMsg(7);
}

QTermsListWgt::QTermsListWgt(QWidget *parent) :  QTableWidget(parent)
{
	setColumnCount(0);
	setRowCount(0);
}

void QTermsListWgt::addTerm(QString text)
{
	QCarnoTextWgt *term = new QCarnoTextWgt(this);
	term->setTermText(text);
	term->setRow(rowCount());
	term->setFont(font());

	setColumnCount(1);
	setRowCount(rowCount() + 1);
	setCellWidget(rowCount() - 1, 0, term);
	verticalHeader()->setVisible(true);

	connect(term, SIGNAL(iamSelectedInRow(int)), this, SLOT(selectTerm(int)));
}

void QTermsListWgt::delSelectedTerm()
{
	if (currentRow() >= 0) {
		removeRow(currentRow());
		termSelected(currentRow());
	}

	if (rowCount() == 0)
		termsListIsEmpty();
}

void QTermsListWgt::selectTerm(int row)
{
	setCurrentCell(row, 0);
	termSelected(row);
}

void QTermsListWgt::resizeEvent(QResizeEvent *event)
{
	if (event->size() != event->oldSize())
		if (rowCount() > 0)
			setColumnWidth(0, event->size().width() - 20);
	QTableWidget::resizeEvent(event);
}

void QLabCarnoCardWgt::on_pushButtonDelTerm_clicked()
{
	if (ui->tableWidgetTermsLst->currentRow() >= 0) {
		userSTerms.remove(currentTerm);
		userNTerms.remove(currentTerm);
		userCovers.remove(currentTerm);
		ui->tableWidgetTermsLst->delSelectedTerm();
		ui->widgetTermEdit->clear();
		updateResult();
		dataEdited();
	}
}

bool QLabCarnoCardWgt::isCoverAndTermOK(QString cover, QString term, int form)
{
	QString genTerm = "";

	if (form == 0)
		return false;

	bool isAdd;
	bool isIn;

	for (int k = 0; k < signsTemplate.size(); k++) {
		isAdd = true;
		for (int n = 0; n < cover.size() - 1; n += 2) {
			isIn = false;
			for (int m = 0; m < signsTemplate[k].size() - 1; m += 2)
				if (cover[n] == signsTemplate[k][m] &&
					cover[n + 1] == signsTemplate[k][m + 1]) {
					isIn = true;
					break;
				}
			if (!isIn) {
				isAdd = false;
				break;
			}
		}
		if (isAdd) {
			if (form == -1) {
				genTerm.append(signsNDF[k] + "*");
			} else if (form == +1) {
				genTerm.append(signsNKF[k] + "+");
			}
		}
	}
	genTerm.remove(genTerm.size() - 1, 1);

	if (genTerm == term)
		return true;
	else
		return false;
}

bool QLabCarnoCardWgt::isUserTermUnique(QString term)
{
	for (int i = 0; i < userSTerms.count(); i++)
		if (term == userSTerms[i])
			return false;
	return true;
}

void QLabCarnoCardWgt::setFunc(int num, QString func)
{
	if (num == currentFuncNum) {
		currentFunc = func;
		ui->tableWidgetCardCarno->setFunc(func);
		for (int i = 0; i < func.size(); i++) {
			ui->tableWidgetFuncPreview->item(i + 1, 1)->setText(QString(func[i]));
			ui->tableWidgetFuncPreview->item(i + 1, 1)->setTextAlignment(Qt::AlignCenter);
		}
	}
}

void QLabCarnoCardWgt::showErrMsg(int errCode)
{
	QString title;
	if (errCode == 1)
		title = "Карта соответствует варианту!";
	else if (errCode == 2)
		title = "Карта не соответствует варианту!";
	else if (errCode == 3)
		title = "Такой терм уже введен!";
	else if (errCode == 4)
		title = "Область склеивания не соответствует терму!";
	else if (errCode == 5)
		title = "Ошибка в области склеивания!";
	else if (errCode == 6)
		title = "Выберите терм и форму (НДФ или НКФ)!";
	else if (errCode == 7)
		title = "Введите карту в соответствии с вариантом!";
	else if (errCode == 8)
		title = "Введите термы!";
	else if (errCode == 9)
		title = "Результат вычисления не соответствует значениям функции!";
	else if (errCode == 10)
		title = "Результат вычисления соответствует значениям функции!\nРешение минимально!";
	else if (errCode == 11)
		title = "Результат вычисления соответствует значениям функции, но решение не минимально!";
	else if (errCode == 12)
		title = "Проверьте результат в базисе \"Буля\"!";
	else if (errCode == 13)
		title = "Определите базис!";
	else if (errCode == 14)
		title = "Базис: Шеффера!\nРезультат вычисления соответствует значениям функции!";
	else if (errCode == 15)
		title = "Базис: Пирса!\nРезультат вычисления соответствует значениям функции!";
	else if (errCode == 16)
		title = "Базис: Шеффера!\nРезультат вычисления не соответствует значениям функции!";
	else if (errCode == 17)
		title = "Базис: Пирса!\nРезультат вычисления не соответствует значениям функции!";
	else if (errCode == 18)
		title = "Ошибка применения операции \"отрицание\" над некоторыми ячейками!";
	else if (errCode == 19)
		title = "Ошибка применения операции \"конъюнкция\" над некоторыми ячейками!";
	else if (errCode == 20)
		title = "Ошибка применения операции \"дизъюнкция\" над некоторыми ячейками!";

	QMessageBox msg(errCode == 1 || errCode == 10 || errCode == 14 || errCode == 15 ? QMessageBox::Information :
																					  QMessageBox::Warning,
					"Внимание!",
					title,
					QMessageBox::Cancel);
	msg.setButtonText(QMessageBox::Cancel, "&Закрыть");
	msg.exec();
}

bool QLabCarnoCardWgt::recvCaclExp(expTree* exp, int x1, int x2, int x3, int x4)
{
	if (exp->op == '!')
		return (!recvCaclExp(exp->lf, x1, x2, x3, x4));
	else if (exp->op == '*')
		return (recvCaclExp(exp->lf, x1, x2, x3, x4) & recvCaclExp(exp->rt, x1, x2, x3, x4));
	else if (exp->op == '+')
		return (recvCaclExp(exp->lf, x1, x2, x3, x4) | recvCaclExp(exp->rt, x1, x2, x3, x4));
	else if (exp->op == '1')
		return x1;
	else if (exp->op == '2')
		return x2;
	else if (exp->op == '3')
		return x3;
	else if (exp->op == '4')
		return x4;

	return 0;
}

void QLabCarnoCardWgt::destroyExpTree(expTree* ptr)
{
	if (ptr != 0) {
		destroyExpTree(ptr->lf);
		destroyExpTree(ptr->rt);
		delete ptr;
	}
}

expTree*QLabCarnoCardWgt::genExpTree(QString func)
{
	expTree *treeItem = 0;

	QChar op;
	int index;

	getExpOp(func, op, index);
	if (index != -1) {
		treeItem = new expTree;
		if (op == '!') {
			treeItem->op = op;
			treeItem->lf = genExpTree(func.right(2));
			treeItem->rt = 0;
		} else if (op == '*' || op == '+') {
			treeItem->op = op;
			treeItem->lf = genExpTree(func.left(index));
			treeItem->rt = genExpTree(func.right(func.size() - index - 1));
		} else {
			treeItem->op = op;
			treeItem->lf = 0;
			treeItem->rt = 0;
		}
	}

	return treeItem;
}

void QLabCarnoCardWgt::getExpOp(QString& func, QChar& op, int& index)
{
	index = INT_MAX;

	int bkts = 0;
	for (int i = 0; i < func.size(); i++)
		if (func[i] == '(' || func[i] == ')') bkts++;

	if (bkts == 2 && func[0] == '(' && func[func.size() - 1] == ')') {
		func.remove(func.size() - 1, 1);
		func.remove(0, 1);
	}

	bkts = 0;
	for (int i = 0; i < func.size(); i++) {
		if (func[i] == '(') bkts++;
		if (func[i] == ')') bkts--;
		if ((func[i] == '*' || func[i] == '+') && bkts == 0) {
			op = func[i];
			index = i;
			return;
		}
	}

	if (func[0] == '!') {
		op = '!';
		index = 0;
	} else if (func[func.size() - 1].isDigit()) {
		index = func.size() - 1;
		op = func[func.size() - 1];
	}

	return;
}

int QLabCarnoCardWgt::power(int num, unsigned int power)
{
	int result;
	result = power == 0 ? 1 : num;

	if (power > 1)
		for (; power > 1; power--)
			result *= num;

	return result;
}

void QLabCarnoCardWgt::resizeEvent(QResizeEvent* event)
{
	if (event->oldSize() != event->size()) {
		ui->pushButtonAddTerm->setMinimumWidth(ui->groupBoxTermsLst->width());
		ui->pushButtonDelTerm->setMinimumWidth(ui->groupBoxTermsLst->width());
	}
	QWidget::resizeEvent(event);
}

void QLabCarnoCardWgt::on_pushButtonCardCheck_clicked()
{
	if (ui->tableWidgetCardCarno->isOK())
		showErrMsg(1);
	else
		showErrMsg(2);
}

void QLabCarnoCardWgt::on_pushButtonCheckResult_clicked()
{
	if (!isResultTested) {
		isResultTested = true;
		resultTestCode = 100;
		if (userSTerms.count() > 0) {
			int num, pow;

			if (resultExp == 0)
				resultExp = genExpTree(resultS);



			for(int cnt = power(2, 4) - 1; cnt > 0; cnt--) {
				num = cnt;
				int arg[4];
				for (int i = 3; i >= 0; i--) {
					pow = power(2, i);
					if (num >= pow) {
						arg[i] = 1;
						num -= pow;
					} else
						arg[i] = 0;
				}

				if (ui->tableWidgetFuncPreview->item(cnt + 1, 1)->text() != "*") {
					if (ui->tableWidgetFuncPreview->item(cnt + 1, 1)->text().toInt() !=
							recvCaclExp(resultExp, arg[3], arg[2], arg[1], arg[0])) {
						resultTestCode = 9;
						showErrMsg(9);
						return;
					}
				}
			}

			bool isOK;
			if (currentForm == -1) {
				for (int i = 0; i < algmTermsD.size(); i++) {
					if (algmTermsD[i].size() == userSTerms.size()) {
						for (int j = 0; j < algmTermsD[i].size(); j++) {
							isOK = false;
							for (int k = 0; k < userSTerms.count(); k++)
								if (algmTermsD[i][j] == userSTerms[k].toStdString()) {
									isOK = true;
									break;
								}
						}
						if (isOK) {
							resultTestCode = 10;
							showErrMsg(10);
							ui->widgetBasisEdit->setExp(resultS);
							return;
						}
					}
				}

				resultTestCode = 11;
				showErrMsg(11);

			} else if (currentForm == 1) {
				for (int i = 0; i < algmTermsK.size(); i++) {
					if (algmTermsK[i].size() == userSTerms.size()) {
						for (int j = 0; j < algmTermsK[i].size(); j++) {
							isOK = false;
							for (int k = 0; k < userSTerms.count(); k++)
								if (algmTermsK[i][j] == userSTerms[k].toStdString()) {
									isOK = true;
									break;
								}
						}
						if (isOK) {
							resultTestCode = 10;
							showErrMsg(10);
							ui->widgetBasisEdit->setExp(resultS);
							return;
						}
					}
				}

				resultTestCode = 11;
				showErrMsg(11);
			}
		} else {
			resultTestCode = 8;
			showErrMsg(8);
		}
	} else
		showErrMsg(resultTestCode);
}

void QLabCarnoCardWgt::on_pushButtonCheckBasis_clicked()
{
	if (!isBasisTested) {
		isBasisTested = true;
		if (resultTestCode == 10 && ui->widgetBasisEdit->getInitExp() == resultS) {
			if (ui->widgetBasisEdit->checkExp() == 0) {
				int num, pow;
				for(int cnt = power(2, 4) - 1; cnt > 0; cnt--) {
					num = cnt;
					int arg[4];
					for (int i = 3; i >= 0; i--) {
						pow = power(2, i);
						if (num >= pow) {
							arg[i] = 1;
							num -= pow;
						} else
							arg[i] = 0;
					}

					if (ui->tableWidgetFuncPreview->item(cnt + 1, 1)->text() != "*") {
						if (ui->tableWidgetFuncPreview->item(cnt + 1, 1)->text().toInt() !=
								ui->widgetBasisEdit->calcExp(arg[3], arg[2], arg[1], arg[0])) {
							if (ui->widgetBasisEdit->getBasis() == "Шеффера") {
								basisTestCode = 16;
								showErrMsg(16);
							} else {
								basisTestCode = 17;
								showErrMsg(17);
							}
							return;
						}
					}
				}

				if (ui->widgetBasisEdit->getBasis() == "Шеффера") {
					basisTestCode = 14;
					showErrMsg(14);
				} else {
					basisTestCode = 15;
					showErrMsg(15);
				}
				return;
			} else {
				basisTestCode = 13;
				showErrMsg(13);
			}
		} else {
			basisTestCode = 12;
			showErrMsg(12);
		}
	} else
		showErrMsg(basisTestCode);
}

void QLabCarnoCardWgt::minimizeFunc()
{
	algmTermsD.clear();
	algmTermsK.clear();

	minimizer.calculate(0, currentFunc.toStdString());
	algmTermsK = minimizer.getCombExps();

	minimizer.calculate(1, currentFunc.toStdString());
	algmTermsD = minimizer.getCombExps();
}
