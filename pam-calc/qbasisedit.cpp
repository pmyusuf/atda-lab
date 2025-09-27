#include "qbasisedit.h"
#include "ui_qbasisedit.h"

QBasisEdit::QBasisEdit(QWidget *parent) :
	QWidget(parent),
	ui(new Ui::QBasisEdit)
{
	ui->setupUi(this);

	ui->textBrowserD->setBttnText("&#183;");
	ui->textBrowserK->setBttnText("+");

	ui->textBrowserN->setBttnText("&#172;");
	ui->textBrowserN->setBttnWdth(ui->textBrowserD->width() * 2 + 6);

	ui->tableWidgetFunc->setColumnCount(0);
	ui->tableWidgetFunc->setRowCount(0);

	ui->tableWidgetFunc->setMaximumHeight(ui->textBrowserN->maximumHeight() + 35);
	ui->tableWidgetFunc->setMinimumHeight(ui->tableWidgetFunc->maximumHeight());

	setMaximumHeight(ui->tableWidgetFunc->maximumHeight() + 6 + ui->label_3->height());
	setMinimumHeight(maximumHeight());

	connect(ui->textBrowserN, SIGNAL(clicked()), this, SLOT(clickedNot()));
	connect(ui->textBrowserD, SIGNAL(clicked()), this, SLOT(clickedMul()));
	connect(ui->textBrowserK, SIGNAL(clicked()), this, SLOT(clickedAdd()));

	connect(ui->textBrowserN, SIGNAL(clicked()), this, SIGNAL(edited()));
	connect(ui->textBrowserD, SIGNAL(clicked()), this, SIGNAL(edited()));
	connect(ui->textBrowserK, SIGNAL(clicked()), this, SIGNAL(edited()));
}

QBasisEdit::~QBasisEdit()
{
	destroyExpTree(currentExpTree);
	delete ui;
}

int QBasisEdit::checkExp()
{
	if (medited) {
		medited = false;
		int cntP = 0;
		int cntS = 0;
		int cntU = 0;
		for (int i = 0; i < currentFunc.count(); i++)
			if (currentFunc[i] == '*')
				cntS++;
			else if (currentFunc[i] == '+')
				cntP++;
			else if (currentFunc[i] == '?')
				cntU++;
		if (cntS > 0 && cntP == 0 && cntU == 0)
			currentSign = "*";
		else if (cntS == 0 && cntP > 0 && cntU == 0)
			currentSign = "+";
		else {
			currentSign = "?";
			checkErrCode = 1;
			return checkErrCode;
		}


		destroyExpTree(currentExpTree);

		currentExpTree = 0;
		currentExpTree = genExpTree(0, currentFunc.count() - 1);


		checkErrCode = 0;
		return checkErrCode;
	} else
		return checkErrCode;
}

int QBasisEdit::calcExp(int x1, int x2, int x3, int x4)
{
	if (checkExp() == 0)
		return recvCaclExp(currentExpTree, x1, x2, x3, x4);
	else
		return -1;
}

QString QBasisEdit::getBasis()
{
	if (checkExp() == 0) {
		if (currentSign == "*")
			return "Шеффера";
		else if (currentSign == "+")
			return "Пирса";
		else
			return "Ошибка";
	} else
		return "Ошибка";
}

QString QBasisEdit::getInitExp()
{
	return initExp;
}

void QBasisEdit::setExp(QString func)
{	
	if (initExp != func) {
		initExp = func;
		currentSign = "?";

		ui->tableWidgetFunc->clear();
		ui->tableWidgetFunc->setColumnCount(0);
		ui->tableWidgetFunc->setRowCount(0);
		ui->tableWidgetFunc->setRowCount(1);

		currentFunc.clear();
		lastItem = -1;
		medited = true;

		QBasisTextWgt* wgt;

		QString chr;
		for (int i = 0; i < func.size(); i++) {

			if (func[i] != '!') {
				wgt = new QBasisTextWgt;

				ui->tableWidgetFunc->setColumnCount(ui->tableWidgetFunc->columnCount() + 1);
				addClearItemsToColumn(ui->tableWidgetFunc->columnCount() - 1);
				if (func[i] == 'x') {
					i++;
					currentFunc.append(func[i]);
					wgt->setTermText("x<span style=\" vertical-align:sub;\">" + QString(func[i]) + "</span>");
				} else {
					if (func[i] == '(' || func[i] == ')') {
						chr = func[i];
						currentFunc.append(func[i]);
					} else {
						chr = "&#9633;";
						wgt->setTermIndex(ui->tableWidgetFunc->columnCount() - 1);
						connect(this, SIGNAL(setTermTextSignal(int,QString)), wgt,
								SIGNAL(setTermTextSignal(int,QString)));
						currentFunc.append('?');
					}
					wgt->setTermText(chr);

				}
				ui->tableWidgetFunc->setCellWidget(ui->tableWidgetFunc->rowCount() - 1,
												   ui->tableWidgetFunc->columnCount() - 1,
												   wgt);
				ui->tableWidgetFunc->setColumnWidth(ui->tableWidgetFunc->columnCount() - 1,
                                                    QFontMetrics(font()).horizontalAdvance("*") + 15);

				connect(wgt, SIGNAL(iAmPressed(QBasisTextWgt*)), this, SLOT(setSelection(QBasisTextWgt*)));
				connect(wgt, SIGNAL(iAmPressedWithCtrl(QBasisTextWgt*)), this,
						SLOT(setSelectionWithCtrl(QBasisTextWgt*)));
				connect(wgt, SIGNAL(iAmPressedWithShift(QBasisTextWgt*)), this,
						SLOT(setSelectionWithShift(QBasisTextWgt*)));
			}
		}
	}
}

void QBasisEdit::saveData(QFileWorker* stream)
{
	QString line;
	stream->setStr(initExp);
	stream->setStr(currentFunc);

	if (ui->tableWidgetFunc->rowCount() > 0)
		stream->setInt((ui->tableWidgetFunc->rowCount() - 1) / 2);
	else
		stream->setInt(0);

	for (int i = ui->tableWidgetFunc->rowCount() - 2; i > 0; i -= 2) {
		line = "";
		for (int j = 0; j < ui->tableWidgetFunc->columnCount(); j++) {
            if (ui->tableWidgetFunc->item(i, j)->background() == Qt::black)
				line.append('!');
			else
				line.append('-');
		}
		stream->setStr(line);
	}
}

void QBasisEdit::openData(QFileWorker* stream)
{
	medited = true;

	initExp = "";
	setExp(stream->getStr());
	currentFunc = stream->getStr();

	bool cont = false;
	int lf = -1;
	int rt = -1;
	QString line;
	int notsCnt = stream->getInt();
	for (int i = 0; i < notsCnt; i++) {
		line = stream->getStr();
		for (int j = 0; j < line.count(); j++) {
			if (line[j] == '!') {
				if (!cont) {
					lf = j;
					rt = j;
					cont = true;
				} else {
					rt = j;
				}
			} else {
				if (lf != -1) {
					NOT(lf, rt);
					lf = -1;
					rt = -1;
					cont = false;
				}
			}
		}
		if (lf != -1)
			NOT(lf, rt);
	}

	for (int i = 0; i < currentFunc.count(); i++)
        if (currentFunc[i] == '*')
			setTermTextSignal(i, "&#183;");
        else if (currentFunc[i] == '+')
			setTermTextSignal(i, "+");
}

void QBasisEdit::setSelection(QBasisTextWgt *wgt)
{
	for (int i = 0; i < ui->tableWidgetFunc->columnCount(); i++)
		if (ui->tableWidgetFunc->cellWidget(ui->tableWidgetFunc->rowCount() - 1, i) == wgt) {
			ui->tableWidgetFunc->item(ui->tableWidgetFunc->rowCount() - 1, i)->setSelected(true);
			lastItem = i;
		} else {
			ui->tableWidgetFunc->item(ui->tableWidgetFunc->rowCount() - 1, i)->setSelected(false);
		}
}

void QBasisEdit::setSelectionWithCtrl(QBasisTextWgt *wgt)
{
	for (int i = 0; i < ui->tableWidgetFunc->columnCount(); i++)
		if (ui->tableWidgetFunc->cellWidget(ui->tableWidgetFunc->rowCount() - 1, i) == wgt) {
			if (ui->tableWidgetFunc->item(ui->tableWidgetFunc->rowCount() - 1, i)->isSelected())
				ui->tableWidgetFunc->item(ui->tableWidgetFunc->rowCount() - 1, i)->setSelected(false);
			else
				ui->tableWidgetFunc->item(ui->tableWidgetFunc->rowCount() - 1, i)->setSelected(true);
			lastItem = i;
			return;
		}
}

void QBasisEdit::setSelectionWithShift(QBasisTextWgt *wgt)
{
	if (lastItem != -1) {
        int l = -1;
        int r = -1;
		for (int i = 0; i < ui->tableWidgetFunc->columnCount(); i++)
			if (ui->tableWidgetFunc->cellWidget(ui->tableWidgetFunc->rowCount() - 1, i) == wgt) {
				if (lastItem <= i) {
					l = lastItem;
					r = i;
				} else {
					l = i;
					r = lastItem;
				}
				lastItem = i;
			}
		for (int i = l; i <= r; i++)
			ui->tableWidgetFunc->item(ui->tableWidgetFunc->rowCount() - 1, i)->setSelected(true);
	}
}

void QBasisEdit::clickedNot()
{
	bool isOk = true;

	int begin = -1;
	int end = -1;
	for (int i = 0; i < ui->tableWidgetFunc->columnCount(); i++) {
		if (ui->tableWidgetFunc->item(ui->tableWidgetFunc->rowCount() - 1, i)->isSelected()) {
			if (begin == -1) {
				begin = i;
				end = i;
			} else
				end = i;
		} else {
			if (begin != -1) {
				if (!NOT(begin, end))
					isOk = false;
				begin = -1;
				end = -1;
			}
		}
	}

	if (begin != -1)
		if (!NOT(begin, end))
			isOk = false;

	if (!isOk)
		showErrMsg(18);

	clearSelection();

	medited = true;
}

void QBasisEdit::clickedMul()
{
	bool isOk = true;
	for (int i = 0; i < ui->tableWidgetFunc->columnCount(); i++)
		if (ui->tableWidgetFunc->item(ui->tableWidgetFunc->rowCount() - 1, i)->isSelected()) {
			if (currentFunc[i] == '+' || currentFunc[i] == '*' || currentFunc[i] == '?') {
				currentFunc[i] = '*';
				MUL(i);
			} else {
				isOk = false;
			}
		}

	if (!isOk)
		showErrMsg(19);

	clearSelection();

	medited = true;
}

void QBasisEdit::clickedAdd()
{
	bool isOk = true;
	for (int i = 0; i < ui->tableWidgetFunc->columnCount(); i++)
		if (ui->tableWidgetFunc->item(ui->tableWidgetFunc->rowCount() - 1, i)->isSelected()) {
			if (currentFunc[i] == '+' || currentFunc[i] == '*' || currentFunc[i] == '?') {
				currentFunc[i] = '+';
				ADD(i);
			} else {
				isOk = false;
			}
		}

	if (!isOk)
		showErrMsg(20);

	clearSelection();

	medited = true;
}

bool QBasisEdit::recvCaclExp(expTree* exp, int x1, int x2, int x3, int x4)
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

void QBasisEdit::destroyExpTree(expTree *ptr)
{
	if (ptr != 0) {
		destroyExpTree(ptr->lf);
		destroyExpTree(ptr->rt);
		delete ptr;
	}
}

expTree *QBasisEdit::genExpTree(int begin, int end, int mNots)
{
	expTree *treeItem = 0;

	QChar op;
	int index;

	getExpOp(begin, end, mNots, op, index);
	if (index != -1) {
		treeItem = new expTree;
		if (op == '!') {
			treeItem->op = op;
			treeItem->lf = genExpTree(begin, end, mNots + 1);
			treeItem->rt = 0;
		} else if (op == '*' || op == '+') {
			treeItem->op = op;
			treeItem->lf = genExpTree(begin, index - 1, mNots);
			treeItem->rt = genExpTree(index + 1, end, mNots);
		} else {
			treeItem->op = op;
			treeItem->lf = 0;
			treeItem->rt = 0;
		}
	}

	return treeItem;
}

void QBasisEdit::getExpOp(int begin, int end, int mNots, QChar &op, int &index)
{
	index = INT_MAX;
	int currentCnt = INT_MAX;
	int newCnt;

	for (int i = begin; i <= end; i++) {
		newCnt = cntOfNots(i);
		if ((currentFunc[i] == '*' || currentFunc[i] == '+') && currentCnt > newCnt - mNots) {
			op = currentFunc[i];
			index = i;
			currentCnt = newCnt - mNots;
		}
	}

	if (index == INT_MAX) {
		if (currentFunc[begin].isDigit()) {
			op = currentFunc[begin];
			index = begin;
		} else if (currentFunc[end].isDigit()) {
			op = currentFunc[end];
			index = end;
		} else {
			op = currentFunc[end - 1];
			index = end - 1;
		}
		currentCnt = cntOfNots(index) - mNots;
	}

	if (index != INT_MAX && currentCnt > 0)
		op = '!';
}

int QBasisEdit::cntOfNots(int index)
{
	int cnt = 0;
	for(int i = 1; i < ui->tableWidgetFunc->rowCount() - 1; i += 2)
        if (ui->tableWidgetFunc->item(i, index)->background() == Qt::black)
			cnt++;
	return cnt;
}

bool QBasisEdit::NOT(int begin, int end)
{

	int bkts = cntOfBrackets(begin, end);
	if ((currentFunc[begin] == '(' && currentFunc[end] == ')' && (bkts > 2 && bkts % 2 == 0)) ||
		(currentFunc[begin].isDigit() && currentFunc[end].isDigit() && bkts == 0)) {

		if (!checkForNot(begin, end)) {
			return false;
		}

		if (ui->tableWidgetFunc->rowCount() == 1) {
			insertClearNotRow(0);
		}

		int lf;
		int rt;
		int eqCnt = 0;
		int row = -1;
		for (int i = ui->tableWidgetFunc->rowCount() - 2; i > 0; i -= 2) {
			if (isMayAddNotInRow(i, begin, end)) {
				setNotInRow(i, begin, end);
				return true;
			} else {
				if (cntOfNotInRowBtwnBE(i, begin, end) == 1 && isNotIsEqual(i, begin, end)) {
					lf = leftOfNotInRow(i, begin);
					rt = rightOfNotInRow(i, end);
					if ((rt - lf + 1) > (end - begin + 1)) {
						row = i + upNotInRow(i, lf, rt);
						setUnNotInRow(row, lf, rt);
						setNotInRow(row, begin, end);
						return true;
					} else if ((rt - lf + 1) == (end - begin + 1)) {
						eqCnt++;
						if (eqCnt == 1) {
							setUnNotInRow(i, begin, end);
							downNotInRows();
							removeClearRows();
							return true;
						}
					}
				}
			}
		}

		insertClearNotRow(0);
		setNotInRow(1, begin, end);

		return true;
	} else
		return false;
}

void QBasisEdit::MUL(int index)
{
	setTermTextSignal(index, "&#183;");
}

void QBasisEdit::ADD(int index)
{
	setTermTextSignal(index, "+");
}

void QBasisEdit::addClearItemsToColumn(int column)
{
	for (int i = 0; i < ui->tableWidgetFunc->rowCount(); i++)
		if (ui->tableWidgetFunc->item(i, column) == 0) {
			ui->tableWidgetFunc->setItem(i, column, new QTableWidgetItem(""));
            ui->tableWidgetFunc->item(i, column)->setBackground(Qt::white);
            ui->tableWidgetFunc->item(i, column)->setForeground(Qt::black);
		}
}


bool QBasisEdit::isMayAddNotInRow(int row, int begin, int end)
{
	for (int i = begin; i <= end; i++)
        if (ui->tableWidgetFunc->item(row, i)->background() == Qt::black)
			return false;
	return true;
}

void QBasisEdit::setNotInRow(int row, int begin, int end)
{
	for (int i = begin; i <= end; i++)
        ui->tableWidgetFunc->item(row, i)->setBackground(Qt::black);
}

void QBasisEdit::setUnNotInRow(int row, int begin, int end)
{
	for (int i = begin; i <= end; i++)
        ui->tableWidgetFunc->item(row, i)->setBackground(Qt::white);
}

void QBasisEdit::insertClearNotRow(int row)
{
	ui->tableWidgetFunc->insertRow(row);
	ui->tableWidgetFunc->setRowHeight(row, 2);
	ui->tableWidgetFunc->insertRow(row);
	ui->tableWidgetFunc->setRowHeight(row, 2);
	for (int i = 0; i < ui->tableWidgetFunc->columnCount(); i++) {
		ui->tableWidgetFunc->setItem(row, i, new QTableWidgetItem(""));
        ui->tableWidgetFunc->item(row, i)->setBackground(Qt::white);
        ui->tableWidgetFunc->item(row, i)->setForeground(Qt::black);
		ui->tableWidgetFunc->setItem(row + 1, i, new QTableWidgetItem(""));
        ui->tableWidgetFunc->item(row + 1, i)->setBackground(Qt::white);
        ui->tableWidgetFunc->item(row + 1, i)->setForeground(Qt::black);
	}
}

int QBasisEdit::lenOfNotInRow(int row, int begin, int end)
{
	return rightOfNotInRow(row, end) - leftOfNotInRow(row, begin) + 1;
}

int QBasisEdit::leftOfNotInRow(int row, int begin)
{
	int left = begin;
	for (int i = begin - 1; i >= 0; i--)
        if (ui->tableWidgetFunc->item(row, i)->background() == Qt::black)
			left--;
		else
			break;
	return left;
}

int QBasisEdit::rightOfNotInRow(int row, int end)
{
	int right = end;
	for (int i = end + 1; i < ui->tableWidgetFunc->columnCount(); i++)
        if (ui->tableWidgetFunc->item(row, i)->background() == Qt::black)
			right++;
		else
			break;
	return right;
}

int QBasisEdit::upNotInRow(int row, int begin, int end)
{
	if (row != 1) {
		row -= 2;
		if (isMayAddNotInRow(row, begin, end)) {
			setNotInRow(row, begin, end);
			return 0;
		} else {
			int lf = leftOfNotInRow(row, begin);
			int rt = rightOfNotInRow(row, end);
			int nr = upNotInRow(row, lf, rt);
			setUnNotInRow(row + nr, lf, rt);
			setNotInRow(row + nr, begin, end);

			return nr;
		}
	} else {
		insertClearNotRow(0);
		setNotInRow(1, begin, end);
		return 2;
	}
}

int QBasisEdit::cntOfNotInRowBtwnBE(int row, int begin, int end)
{
	int cnt = 0;
	bool cont = false;
	for (int i = begin; i <= end; i++)
        if (ui->tableWidgetFunc->item(row, i)->background() == Qt::black) {
			if (!cont) {
				cnt++;
				cont = true;
			}
		} else if (cont)
			cont = false;
	return cnt;
}

bool QBasisEdit::isNotIsEqual(int row, int begin, int end)
{
	for (int i = begin; i <= end; i++)
        if (ui->tableWidgetFunc->item(row, i)->background() == Qt::white)
			return false;
	return true;
}

void QBasisEdit::removeClearRows()
{
	for (int i = ui->tableWidgetFunc->rowCount() - 2; i > 0; i -= 2)
		if (cntOfNotInRowBtwnBE(i, 0, ui->tableWidgetFunc->columnCount() - 1) == 0) {
			ui->tableWidgetFunc->removeRow(i);
			ui->tableWidgetFunc->removeRow(i - 1);
		}
}

void QBasisEdit::clearSelection()
{
	for (int i = 0; i < ui->tableWidgetFunc->columnCount(); i++)
		ui->tableWidgetFunc->item(ui->tableWidgetFunc->rowCount() - 1, i)->setSelected(false);
}

void QBasisEdit::downNotInRows()
{
	int lf;
	int rt;
	int cont;
	for (int i = ui->tableWidgetFunc->rowCount() - 4; i > 0; i -= 2) {
		lf = -1;
		rt = -1;
		cont = false;
		for (int j = 0; j < ui->tableWidgetFunc->columnCount(); j++) {
            if (ui->tableWidgetFunc->item(i, j)->background() == Qt::black) {
				if (!cont) {
					lf = j;
					cont = true;
				} else {
					rt = j;
				}
			} else if (lf != -1) {
				if (isMayAddNotInRow(i + 2, lf, rt)) {
					setUnNotInRow(i, lf, rt);
					setNotInRow(i + 2, lf, rt);
				}
				lf = -1;
				rt = -1;
				cont = false;
			}
		}
	}
}

int QBasisEdit::cntOfBrackets(int begin, int end)
{
	int cnt = 0;
	for (int i = begin; i <= end; i++)
		if (currentFunc[i] == '(' || currentFunc[i] == ')')
			cnt++;
	return cnt;
}

bool QBasisEdit::checkForNot(int x1, int x2)
{
	if (x1 != x2) {
		QVector<QVector<int>> x1Data;
		QVector<QVector<int>> x2Data;
		x1Data.resize(3);
		x2Data.resize(3);

		for (int i = 1; i < ui->tableWidgetFunc->rowCount() - 1; i += 2) {
            if (ui->tableWidgetFunc->item(i, x1)->background() == Qt::black) {
				x1Data[0].append(lenOfNotInRow(i, x1, x1));
				x1Data[1].append(leftOfNotInRow(i, x1));
				x1Data[2].append(rightOfNotInRow(i, x1));
			}
            if (ui->tableWidgetFunc->item(i, x2)->background() == Qt::black) {
				x1Data[0].append(lenOfNotInRow(i, x2, x2));
				x1Data[1].append(leftOfNotInRow(i, x2));
				x1Data[2].append(rightOfNotInRow(i, x2));
			}
		}

		int newNotLen = x2 - x1 +1;

		for (int i = 0; i < x1Data[0].count(); i++) {
			if ((x1Data[0][i] > newNotLen && (x1 < x1Data[1][i] || x2 > x1Data[2][i])) ||
				(x1Data[0][i] < newNotLen && (x1 > x1Data[1][i] || x2 < x1Data[2][i])) ||
				(x1Data[0][i] == newNotLen && (x1 != x1Data[1][i] || x2 != x1Data[2][i])))
				return false;
		}

		for (int i = 0; i < x2Data[0].count(); i++) {
			if ((x2Data[0][i] > newNotLen && (x1 < x2Data[1][i] || x2 > x2Data[2][i])) ||
				(x2Data[0][i] < newNotLen && (x1 > x2Data[1][i] || x2 < x2Data[2][i])) ||
				(x2Data[0][i] == newNotLen && (x1 != x2Data[1][i] || x2 != x2Data[2][i])))
				return false;
		}
		return true;
	} else
		return true;
}

QBasisTextWgt::QBasisTextWgt(QWidget *parent) : QTextBrowser(parent)
{
	setText("");
	connect(this, SIGNAL(setTermTextSignal(int,QString)), this, SLOT(setTermText(int,QString)));
}

void QBasisTextWgt::setTermText(QString text)
{
	setHtml(text);
	setAlignment(Qt::AlignCenter);
	setFrameStyle(QFrame::NoFrame);
	viewport()->setAutoFillBackground(false);
	setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	iAmButton = false;
}

void QBasisTextWgt::setBttnText(QString text)
{
	setMaximumHeight(30);
	setMaximumWidth(30);

	txtOn = "<style>body{background-color:lime;}</style><body>" + text + "</span></body>";
	txtOff = "<style>body{background-color:white;}</style><body>" + text + "</span></body>";

	setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

	toggleOff();

	iAmButton = true;
}

void QBasisTextWgt::setTermIndex(int index)
{
	termIndex = index;
}

void QBasisTextWgt::setBttnWdth(int wdth)
{
	setMaximumWidth(wdth);
}

void QBasisTextWgt::toggleOn()
{
	setHtml(txtOn);
	setAlignment(Qt::AlignCenter);
}

void QBasisTextWgt::toggleOff()
{
	setHtml(txtOff);
	setAlignment(Qt::AlignCenter);
}

void QBasisTextWgt::setTermText(int index, QString text)
{
	if (index == termIndex)
		setTermText(text);
}

void QBasisTextWgt::mousePressEvent(QMouseEvent *e)
{
	if (e->button() == Qt::LeftButton) {
		if (iAmButton) {
			toggleOn();
		} else {
			if (e->modifiers() == Qt::ControlModifier)
				iAmPressedWithCtrl(this);
			else if (e->modifiers() == Qt::ShiftModifier)
				iAmPressedWithShift(this);
			else
				iAmPressed(this);
		}
	}
}

void QBasisTextWgt::mouseReleaseEvent(QMouseEvent *e)
{
	if (e->button() == Qt::LeftButton) {
		if (iAmButton) {
			toggleOff();
			clicked();
		}
	}
}
