#include "qlabworkerwgt.h"
#include "ui_qlabworkerwgt.h"

QLabWorkerWgt::QLabWorkerWgt(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::QLabWorkerWgt)
{
    ui->setupUi(this);

    connect(ui->wgtLabChose, SIGNAL(varChanged(QObject*)), ui->wgtStatusTable, SIGNAL(setVar(QObject*)));
    connect(ui->wgtLabChose, SIGNAL(varChanged(QObject*)), ui->wgtTransitionTable, SIGNAL(setVar(QObject*)));
    connect(ui->wgtLabChose, SIGNAL(varChanged(QObject*)), ui->wgtStructureTable, SIGNAL(setVar(QObject*)));
//  connect(ui->wgtStatusTable, SIGNAL(funcChanged(int, QString)), ui->wgtCarnoCard1, SLOT(setFunc(int, QString)));
//  connect(ui->wgtStatusTable, SIGNAL(funcChanged(int, QString)), ui->wgtCarnoCard2, SLOT(setFunc(int, QString)));
//  connect(ui->wgtStatusTable, SIGNAL(funcChanged(int, QString)), ui->wgtCarnoCard3, SLOT(setFunc(int, QString)));
//	connect(ui->wgtTruthTable, SIGNAL(funcChanged(int, QString)), ui->wgtCarnoCard4, SLOT(setFunc(int, QString)));
//	connect(ui->wgtTruthTable, SIGNAL(funcChanged(int, QString)), ui->wgtCarnoCard5, SLOT(setFunc(int, QString)));
//	connect(ui->wgtTruthTable, SIGNAL(funcChanged(int, QString)), ui->wgtCarnoCard6, SLOT(setFunc(int, QString)));
//	connect(ui->wgtTruthTable, SIGNAL(funcChanged(int, QString)), ui->wgtCarnoCard7, SLOT(setFunc(int, QString)));

//  connect(ui->wgtStatusTable, SIGNAL(funcsIsValid()), ui->wgtCarnoCard1, SLOT(minimizeFunc()));
//  connect(ui->wgtStatusTable, SIGNAL(funcsIsValid()), ui->wgtCarnoCard2, SLOT(minimizeFunc()));
//  connect(ui->wgtStatusTable, SIGNAL(funcsIsValid()), ui->wgtCarnoCard3, SLOT(minimizeFunc()));
//	connect(ui->wgtTruthTable, SIGNAL(funcsIsValid()), ui->wgtCarnoCard4, SLOT(minimizeFunc()));
//	connect(ui->wgtTruthTable, SIGNAL(funcsIsValid()), ui->wgtCarnoCard5, SLOT(minimizeFunc()));
//	connect(ui->wgtTruthTable, SIGNAL(funcsIsValid()), ui->wgtCarnoCard6, SLOT(minimizeFunc()));
//	connect(ui->wgtTruthTable, SIGNAL(funcsIsValid()), ui->wgtCarnoCard7, SLOT(minimizeFunc()));

	connect(ui->wgtLabChose, SIGNAL(dataEdited()), this, SLOT(dataEdited()));
    connect(ui->wgtStatusTable, SIGNAL(dataEdited()), this, SLOT(dataEdited()));
    connect(ui->wgtStructureTable, SIGNAL(dataEdited()), this, SLOT(dataEdited()));
//	connect(ui->wgtCarnoCard1, SIGNAL(dataEdited()), this, SLOT(dataEdited()));
//	connect(ui->wgtCarnoCard2, SIGNAL(dataEdited()), this, SLOT(dataEdited()));
//	connect(ui->wgtCarnoCard3, SIGNAL(dataEdited()), this, SLOT(dataEdited()));
//	connect(ui->wgtCarnoCard4, SIGNAL(dataEdited()), this, SLOT(dataEdited()));
//	connect(ui->wgtCarnoCard5, SIGNAL(dataEdited()), this, SLOT(dataEdited()));
//	connect(ui->wgtCarnoCard6, SIGNAL(dataEdited()), this, SLOT(dataEdited()));
//	connect(ui->wgtCarnoCard7, SIGNAL(dataEdited()), this, SLOT(dataEdited()));
	connect(ui->wgtReport, SIGNAL(dataEdited()), this, SLOT(dataEdited()));

	//---

	connect(ui->tabWidget, SIGNAL(tabsChange(int,int)), this, SLOT(changeTab(int,int)));

    ui->tabWidget->setTabEnabled(1, false);
    ui->tabWidget->setTabEnabled(2, false);
    ui->tabWidget->setTabEnabled(3, false);
    ui->tabWidget->setTabEnabled(4, false);
    ui->tabWidget->setTabEnabled(5, false);
    ui->tabWidget->setTabEnabled(6, false);
    ui->tabWidget->setTabEnabled(7, false);
    ui->tabWidget->setTabEnabled(8, false);
    ui->tabWidget->setTabEnabled(9, false);
}

QLabWorkerWgt::~QLabWorkerWgt()
{
	if (isEdited) {
		QMessageBox msg(QMessageBox::Warning,
						"Внимание!",
						"Все несохранённые данные будут утеряны!\n"
						"Сохранить перед закрытием?",
						QMessageBox::Yes | QMessageBox::No);
		msg.setButtonText(QMessageBox::Yes, "&Да");
		msg.setButtonText(QMessageBox::No, "&Нет");
		msg.setDefaultButton(QMessageBox::Yes);

		if (msg.exec() == QMessageBox::Yes)
			on_pushButtonSave_clicked();
	}
	delete ui;
}

void QLabWorkerWgt::showErrMsg(int errCode)
{
	QString title;
	bool msgType = false;
	if (errCode == 1)
		title = "Ошибка открытия файла на чтение!";
	else if (errCode == 2)
		title = "Файл не соответствует формату!";
	else if (errCode == 3)
		title = "Ошибка открытия файла на запись!";
	else if (errCode == 4) {
		msgType = true;
		title = "Данные сохранены!";
	}

	QMessageBox msg(msgType ? QMessageBox::Information : QMessageBox::Warning,
					"Внимание!",
					title,
					QMessageBox::Cancel);
	msg.setButtonText(QMessageBox::Cancel, "&Закрыть");
	msg.exec();
}

void QLabWorkerWgt::dataEdited()
{
	isEdited = true;
}

void QLabWorkerWgt::saveData(QFileWorker* stream)
{
	for (int i = 0; i < ui->tabWidget->count(); i++)
		stream->setInt(ui->tabWidget->isTabEnabled(i));
	stream->setInt(ui->tabWidget->currentIndex());

	ui->wgtLabChose->saveData(stream);
//    ui->wgtStatusTable->saveData(stream);
//	ui->wgtCarnoCard1->saveData(stream);
//	ui->wgtCarnoCard2->saveData(stream);
//	ui->wgtCarnoCard3->saveData(stream);
//	ui->wgtCarnoCard4->saveData(stream);
//	ui->wgtCarnoCard5->saveData(stream);
//	ui->wgtCarnoCard6->saveData(stream);
//	ui->wgtCarnoCard7->saveData(stream);
	ui->wgtReport->saveData(stream);
}

void QLabWorkerWgt::openData(QFileWorker* stream)
{
	for (int i = 0; i < ui->tabWidget->count(); i++)
		ui->tabWidget->setTabEnabled(i, stream->getInt());
	ui->tabWidget->setCurrentIndex(stream->getInt());

	ui->wgtLabChose->openData(stream);
//    ui->wgtStatusTable->openData(stream);
//	ui->wgtCarnoCard1->openData(stream);
//	ui->wgtCarnoCard2->openData(stream);
//	ui->wgtCarnoCard3->openData(stream);
//	ui->wgtCarnoCard4->openData(stream);
//	ui->wgtCarnoCard5->openData(stream);
//	ui->wgtCarnoCard6->openData(stream);
//	ui->wgtCarnoCard7->openData(stream);
	ui->wgtReport->openData(stream);

	isEdited = false;
}

void QLabWorkerWgt::checkTabs()
{

}

void QLabWorkerWgt::changeTab(int prev, int next)
{
	if (next != -1) {
        bool isOk = true;
		if (next > prev) {
			switch (next) {
				case 1:
					if (ui->wgtLabChose->isOK())
						isOk = true;
					break;
                case 2:
                    if (ui->wgtLabChose->isOK() && ui->wgtStatusTable->isOK())
                        isOk = true;
                    break;
                case 3:
                    if (ui->wgtLabChose->isOK() &&
                        ui->wgtStatusTable->isOK() &&   ui->wgtTransitionTable->isOK())
                        isOk = true;
                    break;
                case 4:
                    if (ui->wgtLabChose->isOK() &&
                        ui->wgtStatusTable->isOK() /*&&
                        ui->wgtCarnoCard1->isOK() &&
                        ui->wgtCarnoCard2->isOK()*/)
                        isOk = true;
                    break;
                case 5:
                    if (ui->wgtLabChose->isOK() &&
                        ui->wgtStatusTable->isOK() /*&&
                        ui->wgtCarnoCard1->isOK() &&
                        ui->wgtCarnoCard2->isOK() &&
                        ui->wgtCarnoCard3->isOK()*/)
                        isOk = true;
                    break;
                case 6:
                    if (ui->wgtLabChose->isOK() &&
                        ui->wgtStatusTable->isOK() /*&&
                        ui->wgtCarnoCard1->isOK() &&
                        ui->wgtCarnoCard2->isOK() &&
                        ui->wgtCarnoCard3->isOK() &&
                        ui->wgtCarnoCard4->isOK()*/)
                        isOk = true;
                    break;
                case 7:
                    if (ui->wgtLabChose->isOK() &&
                        ui->wgtStatusTable->isOK() /*&&
                        ui->wgtCarnoCard1->isOK() &&
                        ui->wgtCarnoCard2->isOK() &&
                        ui->wgtCarnoCard3->isOK() &&
                        ui->wgtCarnoCard4->isOK() &&
                        ui->wgtCarnoCard5->isOK()*/)
                        isOk = true;
                    break;
                case 8:
                    if (ui->wgtLabChose->isOK() &&
                        ui->wgtStatusTable->isOK() /*&&
                        ui->wgtCarnoCard1->isOK() &&
                        ui->wgtCarnoCard2->isOK() &&
                        ui->wgtCarnoCard3->isOK() &&
                        ui->wgtCarnoCard4->isOK() &&
                        ui->wgtCarnoCard5->isOK() &&
                        ui->wgtCarnoCard6->isOK()*/)
                        isOk = true;
                    break;
                case 9:
                    if (ui->wgtLabChose->isOK() &&
                        ui->wgtStatusTable->isOK() /*&&
                        ui->wgtCarnoCard1->isOK() &&
                        ui->wgtCarnoCard2->isOK() &&
                        ui->wgtCarnoCard3->isOK() &&
                        ui->wgtCarnoCard4->isOK() &&
                        ui->wgtCarnoCard5->isOK() &&
                        ui->wgtCarnoCard6->isOK() &&
                        ui->wgtCarnoCard7->isOK()*/)
                        isOk = true;
                    break;
			}
		} else
			isOk = true;

		if (isOk) {
			ui->tabWidget->setTabEnabled(next, true);
			ui->tabWidget->setCurrentIndex(next);
		} else {
			QMessageBox msg(QMessageBox::Warning,
							"Внимание!",
							"Для прехода на эту вкладку, заполните и проверьте данные в предыдущих!",
							QMessageBox::Cancel);
			msg.setButtonText(QMessageBox::Cancel, "&Закрыть");
			msg.exec();
		}
	}
}

void QLabWorkerWgt::connectModules(QLabDataBase *db)
{
    currentDB = db;
    ui->wgtLabChose->connectModules(currentDB);
    ui->wgtStatusTable->connectModules(currentDB);
    ui->wgtTransitionTable->connectModules(currentDB);
    ui->wgtStructureTable->connectModules(currentDB);
//	ui->wgtCarnoCard1->setFuncNum(0);
//	ui->wgtCarnoCard2->setFuncNum(1);
//	ui->wgtCarnoCard3->setFuncNum(2);
//	ui->wgtCarnoCard4->setFuncNum(3);
//	ui->wgtCarnoCard5->setFuncNum(4);
//	ui->wgtCarnoCard6->setFuncNum(5);
//	ui->wgtCarnoCard7->setFuncNum(6);

//	connect(ui->wgtLabChose, SIGNAL(isOK()), this, SLOT(enableSaveBtn()));
}

bool QLabWorkerWgt::openLab()
{
    QString fn = QFileDialog::getOpenFileName(this, "Выберите файл", "", "*.pam-calc");
	if (0 < fn.length()) {
        if (!fn.endsWith(".pam-calc", Qt::CaseInsensitive))
            fn += ".pam-calc";
		QFileWorker stream;
		if (stream.openFile(fn, QIODevice::ReadOnly)) {
            if (stream.getStr() == "pam-calc") {
				openData(&stream);
				stream.closeFile();
				return true;
			} else
				showErrMsg(2);
		} else
			showErrMsg(1);
	}
	return false;
}

bool QLabWorkerWgt::saveLab()
{
    QString fn = QFileDialog::getSaveFileName(this, "Выберите файл", "", "*.pam-calc");
	if (0 < fn.length()) {
        if (!fn.endsWith(".pam-calc", Qt::CaseInsensitive))
            fn += ".pam-calc";
		QFileWorker stream;
		if (stream.openFile(fn, QIODevice::WriteOnly)) {
            stream.setStr("pam-calc");
			saveData(&stream);
			stream.closeFile();
			isEdited = false;
			showErrMsg(4);
			return true;
		} else
			showErrMsg(3);
	}
	return false;
}

void QLabWorkerWgt::newLab()
{

}

void QLabWorkerWgt::on_pushButtonBack_clicked()
{
	if (ui->tabWidget->currentWidget() == ui->tabLabChose) {
		if (1) {
			if (isEdited) {
				QMessageBox msg(QMessageBox::Warning,
								"Внимание!",
								"Вы действительно хотите закрыть текущую лабораторную работу?!",
								QMessageBox::Yes | QMessageBox::No);
				msg.setButtonText(QMessageBox::Yes, "&Да");
				msg.setButtonText(QMessageBox::No, "&Нет");
				msg.setDefaultButton(QMessageBox::No);

				if (msg.exec() == QMessageBox::Yes)
					showWelcomeWgt();
			} else
				showWelcomeWgt();
		} else {
			showWelcomeWgt();
		}
	} else {
		ui->tabWidget->setCurrentIndex(ui->tabWidget->currentIndex() - 1);
	}
}

void QLabWorkerWgt::on_pushButtonNext_clicked()
{
	if (ui->tabWidget->currentIndex() == 0) {
		if (ui->wgtLabChose->isOK()) {
			ui->tabWidget->setTabEnabled(1, true);
			ui->tabWidget->setCurrentIndex(1);
			return;
		}
	} else if (ui->tabWidget->currentIndex() == 1) {
        if (ui->wgtStatusTable->isOK()) {
			ui->tabWidget->setTabEnabled(2, true);
			ui->tabWidget->setCurrentIndex(2);
			return;
		}
    } /*else if (ui->tabWidget->currentIndex() == 2) {
		if (ui->wgtCarnoCard1->isOK()) {
			ui->tabWidget->setTabEnabled(3, true);
			ui->tabWidget->setCurrentIndex(3);
			return;
		}
	} else if (ui->tabWidget->currentIndex() == 3) {
		if (ui->wgtCarnoCard2->isOK()) {
			ui->tabWidget->setTabEnabled(4, true);
			ui->tabWidget->setCurrentIndex(4);
			return;
		}
	} else if (ui->tabWidget->currentIndex() == 4) {
		if (ui->wgtCarnoCard3->isOK()) {
			ui->tabWidget->setTabEnabled(5, true);
			ui->tabWidget->setCurrentIndex(5);
			return;
		}
    } else if (ui->tabWidget->currentIndex() == 5) {
		if (ui->wgtCarnoCard4->isOK()) {
			ui->tabWidget->setTabEnabled(6, true);
			ui->tabWidget->setCurrentIndex(6);
			return;
		}
	} else if (ui->tabWidget->currentIndex() == 6) {
		if (ui->wgtCarnoCard5->isOK()) {
			ui->tabWidget->setTabEnabled(7, true);
			ui->tabWidget->setCurrentIndex(7);
			return;
		}
	} else if (ui->tabWidget->currentIndex() == 7) {
		if (ui->wgtCarnoCard6->isOK()) {
			ui->tabWidget->setTabEnabled(8, true);
			ui->tabWidget->setCurrentIndex(8);
			return;
		}
	} else if (ui->tabWidget->currentIndex() == 8) {
		if (ui->wgtCarnoCard7->isOK()) {
			ui->tabWidget->setTabEnabled(9, true);
			ui->tabWidget->setCurrentIndex(9);
			return;
		}
    }*/

	if (ui->tabWidget->currentIndex() == 0) {
		QMessageBox msg(QMessageBox::Warning,
						"Внимание!",
						"Для прехода на следующую вкладку, введите вариант лабораторной работы и нажмите \"Применить\"!",
						QMessageBox::Cancel);
		msg.setButtonText(QMessageBox::Cancel, "&Закрыть");
		msg.exec();
	} else if (ui->tabWidget->currentIndex() != 9) {
		QMessageBox msg(QMessageBox::Warning,
						"Внимание!",
						"Для прехода на следующую вкладку, заполните и проверьте данные!",
						QMessageBox::Cancel);
		msg.setButtonText(QMessageBox::Cancel, "&Закрыть");
		msg.exec();
	}
}

QLabTabWgt::QLabTabWgt(QWidget *parent) : QTabWidget(parent)
{
	QTabBarWgt* newTabBar = new QTabBarWgt(this);
	connect(newTabBar, SIGNAL(tabsChange(int,int)), this, SIGNAL(tabsChange(int,int)));
	setTabBar(newTabBar);
}

QTabBarWgt::QTabBarWgt(QWidget *parent) : QTabBar(parent)
{

}

void QTabBarWgt::mousePressEvent(QMouseEvent *event)
{
	tabsChange(currentIndex(), tabAt(event->pos()));
}

void QLabWorkerWgt::on_pushButtonSave_clicked()
{
	saveLab();
}
