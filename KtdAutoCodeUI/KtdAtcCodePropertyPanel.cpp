/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcCodePropertyPanel.cpp
 */

// Qt

// Kt
#include "KtdAtcCodePropertyPanel.h"
#include "KtdActionParam.h"
#include "KtwActionToolbar.h"
#include "ui_KtdAtcCodePropertyFrame.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcCodePropertyPanel::KtdAtcCodePropertyPanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _title1()
    , ui(new Ui::KtdAtcCodePropertyFrame)
    , parameter(nullptr) {
}
//--------------------------------------------------------
KtdAtcCodePropertyPanel::~KtdAtcCodePropertyPanel() {
    // not release, let Qt to release
    _layout     = nullptr;
    _labelTitle = nullptr;

    // not use
    parameter = nullptr; // not use

    // release
    KTDelete(ui);
}
//--------------------------------------------------------
KtCode KtdAtcCodePropertyPanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("PROPERTY"));
    KtwBasePanel::setMinimumHeight(150);
    KtwBasePanel::setBaseSize(600, 300);
    // KtwBasePanel::setIcon("ktd-receiver-toolbar-property.svg"); // icon
    KtCode code = KtwBasePanel::build(); // build

    // toolbar
    {
        KtwActionToolbar* toolbar = new KtwActionToolbar(this);
        toolbar->_toolButtonStyle = Qt::ToolButtonIconOnly;
        toolbar->_iconSize        = QSize(20, 20);

        // build toolbar by iid
        code =
            toolbar->build(KT_IID_TOOLBAR_KtdAutoCode_Property, KtwActionToolbar::HorizontalIcon);
        KtwBasePanel::addTitleWidget(new QFrame(this), 1);
        KtwBasePanel::addTitleWidget(toolbar, 0);

        // pass action signal
        connect(toolbar, &KtwActionToolbar::sendAction,
                [ = ](const QString& iid, const QString& value) {
                    // debug
                    qDebug() << iid << "," << value;
                    emit sendAction(iid, value);
                });
    }

    // add a center widget as the father of ui
    QWidget* center = new QWidget(this); // initial center
    KtwBasePanel::addWidget(center, 1);  // add to layout
    ui->setupUi(center);                 // initial ui

    initialComboImgColorCount(); // initial count

    UpdateDialog(); // Update dialog
    return 0;
}
//----------------------------------------
void KtdAtcCodePropertyPanel::initialComboImgColorCount() {
    // TODO delete
}
//----------------------------------------
void KtdAtcCodePropertyPanel::onValueChanged() {
    if (nullptr == parameter) return; // check
    this->UpdateInfos();              // get values
    this->UpdateDialog();             // refresh dialog
    emit valueChanged();              // send signal

    qDebug() << parameter->json(); // for debug values
}
//----------------------------------------
void KtdAtcCodePropertyPanel::showMessage(const QString& msg) {
    qDebug() << msg;
}
//-----------------------------------------------
void KtdAtcCodePropertyPanel::SetAcceptOnNotifyOfValueChange(bool isConnect) {
    KT_DEBUG_FUNCTION_NAME_QT();

    if (isConnect) {
        connect(ui->lineEditNamePrefix, SIGNAL(textChanged(const QString&)), this,
                SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
        connect(ui->lineEditNameMiddle, SIGNAL(textChanged(const QString&)), this,
                SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
        connect(ui->lineEditNameSpace, SIGNAL(textChanged(const QString&)), this,
                SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
    }
    else {
        disconnect(ui->comboBoxAppendFunction, 0, 0, 0); // disconnect all
        disconnect(ui->lineEditNamePrefix, 0, 0, 0);     // disconnect all
        disconnect(ui->lineEditNameMiddle, 0, 0, 0);     // disconnect all
        disconnect(ui->lineEditNameSpace, 0, 0, 0);      // disconnect all
    }
}
//----------------------------------------
void KtdAtcCodePropertyPanel::setParameter(KtdAutoCodeParam_spr& smart) {
    parameter = smart;
}
//----------------------------------------
int KtdAtcCodePropertyPanel::UpdateDialog() {
    if (nullptr == parameter) return 0;
    KT_DEBUG_FUNCTION_NAME_QT();
    SetAcceptOnNotifyOfValueChange(false); // disconnect

    //===========================================
    // Kt Auto Code: Param Update QT Dialog
    //===========================================

    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE DIALOG

    // clang-format off

    // 1, CurrentFolder, ,NO ACTION, QLineEdit,0

    // 2, CurrentFile, ,NO ACTION, ,0

    // 3, NamePrefix, 
    ui->lineEditNamePrefix->setText( parameter->NamePrefix);

    // 4, NameMiddle, 
    ui->lineEditNameMiddle->setText( parameter->NameMiddle);

    // 5, NameSpace, 
    ui->lineEditNameSpace->setText( parameter->NameSpace);

    // 6, AppendFunction, 
    ui->comboBoxAppendFunction->setEditText(parameter->AppendFunction);

    // 7, suffixList, ,NO ACTION, ,0

    // 8, SearchStr, 
    // ui->lineEditSearchStr->setText( parameter->SearchStr);

    // 9, ReplaceStr, 
    // ui->lineEditReplaceStr->setText( parameter->ReplaceStr);

    // 10, IsSingleSuffix, ,NO ACTION, QCheckBox,0

    // 11, ControlReplace, 
    // ui->checkBoxControlReplace0->setChecked( parameter->ControlReplace & (1<<0));
    // ui->checkBoxControlReplace1->setChecked( parameter->ControlReplace & (1<<1));
    // ui->checkBoxControlReplace2->setChecked( parameter->ControlReplace & (1<<2));
    // ui->checkBoxControlReplace3->setChecked( parameter->ControlReplace & (1<<3));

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
    // ui->checkBoxControlOutput0->setChecked( parameter->ControlOutput & (1<<0));
    // ui->checkBoxControlOutput1->setChecked( parameter->ControlOutput & (1<<1));

    // 25, outputList, ,NO ACTION, ,0

    // 100, RecentFolders, ,NO ACTION, QComboBox,0

    // 101, fileList, ,NO ACTION, ,0

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE DIALOG

    SetAcceptOnNotifyOfValueChange(true); // connect

    //=User code here:==========================================

    UpdateSensitivity();

    return 0;
}
//----------------------------------------
int KtdAtcCodePropertyPanel::UpdateInfos() {
    if (nullptr == parameter) return 0;

    //===========================================
    // Kt Auto Code: Param Update QT param
    //===========================================

    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE INFORS

    // clang-format off

    // 1, CurrentFolder, ,NO ACTION, QLineEdit,0

    // 2, CurrentFile, ,NO ACTION, ,0

    // 3, NamePrefix, 
    parameter->NamePrefix = ui->lineEditNamePrefix->text();

    // 4, NameMiddle, 
    parameter->NameMiddle = ui->lineEditNameMiddle->text();

    // 5, NameSpace, 
    parameter->NameSpace = ui->lineEditNameSpace->text();

    // 6, AppendFunction, 
    parameter->AppendFunction = ui->comboBoxAppendFunction->currentText();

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

    return 0;
}
//----------------------------------------
void KtdAtcCodePropertyPanel::UpdateSensitivity() {
    // TODO: Place your sensitivity and visibility code here.
}
