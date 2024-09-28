/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtwOutputPanel.cpp
 */

// Qt
#include <QCheckBox>
#include <QLabel>
#include <QTextEdit>
#include <QVBoxLayout>

// Kt
#include "KtdActionParam.h"
#include "KtwActionToolbar.h"
#include "KtwOutputPanel.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtwOutputPanel::KtwOutputPanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _title1()
    , _textBox(nullptr)
    , _checkBoxAutoClear(nullptr)
    , _checkBoxPrintCodes(nullptr)
    , parameter(nullptr) {
}
//--------------------------------------------------------
KtwOutputPanel::~KtwOutputPanel() {
    _layout             = nullptr;
    _labelTitle         = nullptr;
    _textBox            = nullptr;
    _checkBoxAutoClear  = nullptr;
    _checkBoxPrintCodes = nullptr;

    // not use
    parameter = nullptr; // not use
}
//--------------------------------------------------------
KtCode KtwOutputPanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("OUTPUT"));
    KtwBasePanel::setMinimumHeight(150);
    KtwBasePanel::setBaseSize(600, 300);
    // KtwBasePanel::setIcon("cn.kt.doc.AutoCode.Panel.Output.svg"); // icon
    KtCode code = KtwBasePanel::build(); // build

    // toolbar
    {
        KtwActionToolbar* toolbar = new KtwActionToolbar(this);
        toolbar->_toolButtonStyle = Qt::ToolButtonIconOnly;
        toolbar->_iconSize        = QSize(20, 20);

        // build toolbar by iid
        code = toolbar->build(KT_IID_TOOLBAR_KtdAutoCode_Output, KtwActionToolbar::HorizontalIcon);
        KtwBasePanel::addTitleWidget(toolbar, 1);

        // pass action signal
        connect(toolbar, &KtwActionToolbar::sendAction,
                [ = ](const QString& iid, const QString& value) {
                    // debug
                    qDebug() << iid << "," << value;
                    emit sendAction(iid, value);
                });

        // check box
        _checkBoxAutoClear = new QCheckBox("Auto Clear", this);
        KtwBasePanel::addTitleWidget(_checkBoxAutoClear, 0);
        _checkBoxPrintCodes = new QCheckBox("Print Codes", this);
        KtwBasePanel::addTitleWidget(_checkBoxPrintCodes, 0);

        connect(_checkBoxAutoClear, &QCheckBox::stateChanged, this,
                &KtwOutputPanel::onValueChanged);
        connect(_checkBoxPrintCodes, &QCheckBox::stateChanged, this,
                &KtwOutputPanel::onValueChanged);
    }

    // 主框架
    QFrame* center = new QFrame(this);
    KtwBasePanel::addWidget(center, 1); // add to layout

    // 创建一个 QVBoxLayout 作为窗口的布局
    QVBoxLayout* layout = new QVBoxLayout(center);
    // 创建一个 QTextEdit 控件
    _textBox = new QTextEdit(center);
    // 将 QTextEdit 控件添加到布局中
    layout->addWidget(_textBox);

    _textBox->setStyleSheet("background-color:#FFFFFF;border:none");
    _textBox->setPlainText("");

    // text_edit->setWordWrap(true);

    return 0;
}
//--------------------------------------------------------
QString KtwOutputPanel::getTextBox() {
    KT_DEBUG_FUNCTION_NAME_QT();
    return _textBox->toPlainText();
}
//----------------------------------------
void KtwOutputPanel::onValueChanged() {
    if (nullptr == parameter) return; // check
    this->UpdateInfos();              // get values
    qDebug() << parameter->json();    // for debug values
}
//----------------------------------------
void KtwOutputPanel::setParameter(KtdAutoCodeParam_spr& smart) {
    parameter = smart;
}
//--------------------------------------------------------
void KtwOutputPanel::setTextBox(QString text) {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (nullptr == parameter) return; // check

    parameter->outputList.append(text); // 增加新的QString到列表
    QString outputText;
    for (int i = 0; i < parameter->outputList.count(); i++) {
        if (parameter->outputList[ i ] != "") {
            outputText += parameter->outputList[ i ];
            outputText += "\n";
        }
    }
    _textBox->setPlainText(outputText);
}
//----------------------------------------
int KtwOutputPanel::UpdateInfos() {
    if (nullptr == parameter) return 0;

    // ===========================================
    // Kt Auto Code: Param Update QT param
    // ===========================================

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

    // update ui to param

    parameter->ControlOutput = 0;
    if (_checkBoxAutoClear->isChecked()) {
        parameter->ControlOutput = parameter->ControlOutput | (1 << 0);
    }
    if (_checkBoxPrintCodes->isChecked()) {
        parameter->ControlOutput = parameter->ControlOutput | (1 << 1);
    }

    return 0;
}
