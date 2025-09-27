#include "qlabvarchosewgt.h"
#include "ui_qlabvarchosewgt.h"
#include "qlabstructuretablewgt.h"
#include "ui_qlabstructuretablewgt.h"

#include <QVector>
#include <QDebug>

QLabVarChoseWgt::QLabVarChoseWgt(QWidget *parent) : QWidget(parent), ui(new Ui::QLabVarChoseWgt)
{
    ui->setupUi(this);
	connect(ui->lineEditChosenVar, SIGNAL(returnPressed()), ui->pushButtonChoseVar, SLOT(click()));

}



void QLabVarChoseWgt::connectModules(QLabDataBase *db)
{
    currentDB = db;

	if (currentDB->getDBState())
		ui->labelVarCnt->setText(QString::number(currentDB->countVars()));
	else
		ui->labelVarCnt->setText("0");
}

void QLabVarChoseWgt::saveData(QFileWorker* stream)
{
//	ui->lineEditChosenVar->setEnabled(true);
//	ui->pushButtonChoseVar->setEnabled(true);

//	stream->setInt(currentVarNum);
//	stream->setStr(currentVar);
}

void QLabVarChoseWgt::openData(QFileWorker* stream)
{
//	currentVarNum = stream->getInt();
//	currentVar = stream->getStr();
//	ui->lineEditChosenVar->setText(QString::number(currentVarNum));
//	ui->textBrowserVarPreview->setVarPreview(currentVar);

//	ui->lineEditChosenVar->setEnabled(false);
//	ui->pushButtonChoseVar->setEnabled(false);

//	varChanged(currentVar);
}

bool QLabVarChoseWgt::isOK()
{
	if (currentVarNum > 0) {
		return true;
	} else
		return false;
}

QLabVarChoseWgt::~QLabVarChoseWgt()
{
	delete ui;
}

void QLabVarChoseWgt::showErrMsg()
{
	QMessageBox msg(QMessageBox::Warning,
					"Внимание!",
                    "Вариант работы должен быть от 1 до " +
					QString::number(currentDB->countVars()) + "!",
					QMessageBox::Cancel);
	msg.setButtonText(QMessageBox::Cancel, "&Закрыть");
	msg.exec();
}

QVarPreviewWgt::QVarPreviewWgt(QWidget *parent) : QTextBrowser(parent)
{
	setText("Вариант не выбран!");
	setAlignment(Qt::AlignCenter);
	setMaximumHeight(QFontMetrics(font()).height() + 18);
    setMinimumHeight(maximumHeight());
	setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

void QVarPreviewWgt::setVarPreview(QString text, bool edit)
{
    QString niceText = text;

    qDebug() << text;

    if (edit){
        for (int i = 0; i < niceText.count(); ++i) {
            if (niceText.at(i) == ' ') {
                niceText.replace(i, 1, ",");
            }
        }
    }

    setHtml(niceText);
    setAlignment(Qt::AlignCenter);
}

void QLabVarChoseWgt::on_pushButtonChoseVar_clicked()
{
	if (ui->lineEditChosenVar->text().toInt() > 0 && ui->lineEditChosenVar->text().toInt() <= currentDB->countVars()) {
		currentVarNum = ui->lineEditChosenVar->text().toInt();
        QObject* obj = currentDB->getVar(currentVarNum - 1);

//        currentVar = currentDB->getVar(currentVarNum - 1);
        ui->textBrowserVarPreviewZero->setVarPreview(obj->property("zero").toString(), true);
        ui->textBrowserVarPreviewOne->setVarPreview(obj->property("one").toString(), true);
        QVector<QString> vecTrigger = {"RS", "D", "T", "JK"};
        QVector<QString> vecBasis = {"Буля", "Шеффера", "Пирса"};
        int trigger_index = obj->property("trigger").toInt();
        int basis_index = obj->property("basis").toInt();
        ui->textBrowserVarPreviewTrigger->setVarPreview(vecTrigger[trigger_index], false);
        ui->textBrowserVarPreviewBasis->setVarPreview(vecBasis[basis_index], false);


        dataEdited();
        varChanged(obj);
	} else
		showErrMsg();

}

