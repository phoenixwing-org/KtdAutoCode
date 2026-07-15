/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtwOutputPanel.cpp
 */

// Qt
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QLabel>
#include <QTextEdit>
#include <QVBoxLayout>

// Kt
#include "KtdActionParam.h"
#include "KtwActionToolbar.h"
#include "KtwOutputPanel.h"

// inside
#include "KtdAutoCodeView.h"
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
        _checkBoxAutoClear->setChecked(true);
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
//-------------------------------------------
void KtwOutputPanel::copyToClipboard() {
    QString     text      = _textBox->toPlainText();
    QClipboard* clipboard = QApplication::clipboard();
    clipboard->setText(text);
}
//--------------------------------------------------------
void KtwOutputPanel::messageAppendLine(const QString& text) {
    static int counter = 0;
    QString    msg     = QString("[%1] [%2]").arg(KtTimer::GetTimeString().str()).arg(++counter);
    _textBox->append(msg);
    _textBox->append(text);
}
//--------------------------------------------------------
void KtwOutputPanel::messageClear() {
    _textBox->clear();
}
//----------------------------------------
void KtwOutputPanel::onValueChanged() {
    this->UpdateInfos(); // get values
}
//----------------------------------------
void KtwOutputPanel::setParameter(KtdAutoCodeParam_spr& smart) {
    parameter = smart;
}
//----------------------------------------
int KtwOutputPanel::UpdateInfos() {
    if (nullptr == parameter) return 0;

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
