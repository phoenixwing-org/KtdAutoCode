/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcFindReplacePanel.cpp
 */

// Qt
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

// Ktd
#include "KtdActionParam.h"
#include "KtdAtcFindReplacePanel.h"
// ktw
#include "KtwActionToolbar.h"
#include "KtwToolButton.h"

#include "ui_KtdAtcFindReplaceFrame.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcFindReplacePanel::KtdAtcFindReplacePanel(QWidget* parent)
    : KtwBasePanel(parent)
    , ui(new Ui::KtdAtcFindReplaceFrame)
    , parameter(nullptr) {
}
//--------------------------------------------------------
KtdAtcFindReplacePanel::~KtdAtcFindReplacePanel() {

    // not use
    parameter = nullptr; // not use

    // release
    KTDelete(ui);
}
//--------------------------------------------------------
KtCode KtdAtcFindReplacePanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("SEARCH"));
    KtwBasePanel::setMinimumHeight(IAMGE_PROPERTY_HEIGHT);
    KtwBasePanel::setBaseSize(IAMGE_PROPERTY_WIDTH, IAMGE_PROPERTY_HEIGHT);
    // KtwBasePanel::setIcon("cn.kt.doc.AutoCode.Panel.Search.svg"); // icon
    KtCode code = KtwBasePanel::build(); // build

    // add a center widget as the father of ui
    QWidget* center = new QWidget(this); // initial center
    KtwBasePanel::addWidget(center, 1);  // add to layout
    ui->setupUi(center);                 // initial ui

    // pass action signal
    connect(ui->toolButtonSearch, &QToolButton::clicked, [ = ]() {
        onValueChanged();
        emit sendAction("cn.kt.doc.AutoCode.Search.Search", "");
    });
    connect(ui->toolButtonReplace, &QToolButton::clicked, [ = ]() {
        onValueChanged();
        emit sendAction("cn.kt.doc.AutoCode.Search.Replace", "");
    });

    connect(this, SIGNAL(searchReplace()), this, SLOT(onValueChanged()));

    // TODO set default value
    ui->lineEditSearchStr->setText("SourceFolder");
    ui->lineEditReplaceStr->setText("CurrentFolder");
    UpdateDialog(); // Update dialog
    return 0;
}
//----------------------------------------
void KtdAtcFindReplacePanel::onValueChanged() {
    if (nullptr == parameter) return; // check
    this->UpdateInfos();              // get values
    this->UpdateDialog();             // refresh dialog
    // emit valueChanged();              // send signal

    qDebug() << parameter->json(); // for debug values
}
//----------------------------------------
void KtdAtcFindReplacePanel::showMessage(const QString& msg) {
    qDebug() << msg;
}
//-----------------------------------------------
void KtdAtcFindReplacePanel::SetAcceptOnNotifyOfValueChange(bool isConnect) {
}
//----------------------------------------
void KtdAtcFindReplacePanel::setParameter(KtdAutoCodeParam_spr& smart) {
    parameter = smart;
}
//----------------------------------------
int KtdAtcFindReplacePanel::UpdateDialog() {
    if (nullptr == parameter) return 0;
    KT_DEBUG_FUNCTION_NAME_QT();
    SetAcceptOnNotifyOfValueChange(false); // disconnect

    // //===========================================
    // // Kt Auto Code: Param Update QT Dialog
    // //===========================================

    // // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE DIALOG

    // // clang-format off

    // // 1, CurrentFolder, ,NO ACTION, QLineEdit,0

    // // 2, CurrentFile, ,NO ACTION, ,0

    // // 3, NamePrefix,
    // ui->lineEditNamePrefix->setText( parameter->NamePrefix);

    // // 4, NameMiddle,
    // ui->lineEditNameMiddle->setText( parameter->NameMiddle);

    // // 5, NameSpace,
    // ui->lineEditNameSpace->setText( parameter->NameSpace);

    // // 6, AppendFunction,
    // ui->comboBoxAppendFunction->setEditText(parameter->AppendFunction);

    // // 7, suffixList, ,NO ACTION, ,0

    // // 8, SearchStr,
    // ui->lineEditSearchStr->setText( parameter->SearchStr);

    // // 9, ReplaceStr,
    // ui->lineEditReplaceStr->setText( parameter->ReplaceStr);

    // // 10, IsSingleSuffix, ,NO ACTION, QCheckBox,0

    // // 11, ControlReplace,
    // ui->checkBoxControlReplace0->setChecked( parameter->ControlReplace & (1<<0));
    // ui->checkBoxControlReplace1->setChecked( parameter->ControlReplace & (1<<1));
    // ui->checkBoxControlReplace2->setChecked( parameter->ControlReplace & (1<<2));
    // ui->checkBoxControlReplace3->setChecked( parameter->ControlReplace & (1<<3));

    // // 12, spModelMain, ,NO ACTION, ,0

    // // 13, selectedRow, ,NO ACTION, ,0

    // // 14, tempItem, ,NO ACTION, ,0

    // // 15, folderCount, ,NO ACTION, ,0

    // // 16, fileCount, ,NO ACTION, ,0

    // // 17, textCount, ,NO ACTION, ,0

    // // 18, textCounts, ,NO ACTION, ,0

    // // 19, stringOutput, ,NO ACTION, ,0

    // // 20, stringOutputFolder, ,NO ACTION, ,0

    // // 21, stringOutputFile, ,NO ACTION, ,0

    // // 22, stringOutputText, ,NO ACTION, ,0

    // // 23, flagTableChanged, ,NO ACTION, ,0

    // // 24, ControlOutput,
    // ui->checkBoxControlOutput0->setChecked( parameter->ControlOutput & (1<<0));
    // ui->checkBoxControlOutput1->setChecked( parameter->ControlOutput & (1<<1));

    // // 25, outputList, ,NO ACTION, ,0

    // // 100, RecentFolders, ,NO ACTION, QComboBox,0

    // // 101, fileList, ,NO ACTION, ,0

    // // clang-format on
    // // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE DIALOG

    // 8, SearchStr,
    ui->lineEditSearchStr->setText(parameter->SearchStr);

    // 9, ReplaceStr,
    ui->lineEditReplaceStr->setText(parameter->ReplaceStr);

    // 11, ControlReplace,
    ui->checkBoxControlReplace0->setChecked(parameter->ControlReplace & (1 << 0));
    ui->checkBoxControlReplace1->setChecked(parameter->ControlReplace & (1 << 1));
    ui->checkBoxControlReplace2->setChecked(parameter->ControlReplace & (1 << 2));

    SetAcceptOnNotifyOfValueChange(true); // connect

    //=User code here:==========================================
    UpdateSensitivity();

    return 0;
}
//----------------------------------------
int KtdAtcFindReplacePanel::UpdateInfos() {
    if (nullptr == parameter) return 0;

    //===========================================
    // Kt Auto Code: Param Update QT param
    //===========================================

    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE INFORS

    // clang-format off

    // 1, CurrentFolder, ,NO ACTION, QLineEdit,0

    // 2, CurrentFile, ,NO ACTION, ,0

    // 3, NamePrefix, 
    // parameter->NamePrefix = ui->lineEditNamePrefix->text();

    // 4, NameMiddle, 
    // parameter->NameMiddle = ui->lineEditNameMiddle->text();

    // 5, NameSpace, 
    // parameter->NameSpace = ui->lineEditNameSpace->text();

    // 6, AppendFunction, 
    // parameter->AppendFunction = ui->comboBoxAppendFunction->currentText();

    // 7, suffixList, ,NO ACTION, ,0

    // 8, SearchStr, 
    // parameter->SearchStr = ui->lineEditSearchStr->text();

    // 9, ReplaceStr, 
    // parameter->ReplaceStr = ui->lineEditReplaceStr->text();

    // 10, IsSingleSuffix, ,NO ACTION, QCheckBox,0

    // 11, ControlReplace, 
    // parameter->ControlReplace=0;
    // if (ui->checkBoxControlReplace0->isChecked()) { parameter->ControlReplace = parameter->ControlReplace | (1<<0); }
    // if (ui->checkBoxControlReplace1->isChecked()) { parameter->ControlReplace = parameter->ControlReplace | (1<<1); }
    // if (ui->checkBoxControlReplace2->isChecked()) { parameter->ControlReplace = parameter->ControlReplace | (1<<2); }
    // if (ui->checkBoxControlReplace3->isChecked()) { parameter->ControlReplace = parameter->ControlReplace | (1<<3); }


    // 12, spModelMain, ,NO ACTION, ,0

    // 13, selectedRow, ,NO ACTION, ,0

    // 14, tempItem, ,NO ACTION, ,0

    // 15, folderCount, ,NO ACTION, ,0

    // 16, fileCount, ,NO ACTION, ,0

    // 17, textCount, ,NO ACTION, ,0

    // 18, textCounts, ,NO ACTION, ,0

    // 19, stringOutput, ,NO ACTION, ,0

    // 20, stringOutputFolder, ,NO ACTION, ,0

    // 21, stringOutputFile, ,NO ACTION, ,0

    // 22, stringOutputText, ,NO ACTION, ,0

    // 23, flagTableChanged, ,NO ACTION, ,0

    // 24, ControlOutput, 
    // parameter->ControlOutput=0;
    // if (ui->checkBoxControlOutput0->isChecked()) { parameter->ControlOutput = parameter->ControlOutput | (1<<0); }
    // if (ui->checkBoxControlOutput1->isChecked()) { parameter->ControlOutput = parameter->ControlOutput | (1<<1); }

    // 25, outputList, ,NO ACTION, ,0

    // 100, RecentFolders, ,NO ACTION, QComboBox,0

    // 101, fileList, ,NO ACTION, ,0

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE INFORS

    //=User code here:==========================================
    // 8, SearchStr,
    parameter->SearchStr = ui->lineEditSearchStr->text();

    // 9, ReplaceStr,
    parameter->ReplaceStr = ui->lineEditReplaceStr->text();

    // 10, IsSingleSuffix, ,NO ACTION, QCheckBox,0

    // 11, ControlReplace,
    parameter->ControlReplace = 0;
    if (ui->checkBoxControlReplace0->isChecked()) {
        parameter->ControlReplace = parameter->ControlReplace | (1 << 0);
    }
    if (ui->checkBoxControlReplace1->isChecked()) {
        parameter->ControlReplace = parameter->ControlReplace | (1 << 1);
    }
    if (ui->checkBoxControlReplace2->isChecked()) {
        parameter->ControlReplace = parameter->ControlReplace | (1 << 2);
    }

    return 0;
}
//----------------------------------------
void KtdAtcFindReplacePanel::UpdateSensitivity() {
    // TODO: Place your sensitivity and visibility code here.
}
