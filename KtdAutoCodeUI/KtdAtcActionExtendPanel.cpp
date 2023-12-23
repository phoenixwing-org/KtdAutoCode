/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcActionExtendPanel.cpp
 */

// Qt
#include <QVBoxLayout>

// Kt
#include "KtdAtcActionExtendPanel.h"
#include "KtwActionToolbar.h"
#include "ui_KtdAtcConfigFilesFrame.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcActionExtendPanel::KtdAtcActionExtendPanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _title1()
    , ui(new Ui::KtdAtcConfigFilesFrame)
    , parameter(nullptr){
}
//--------------------------------------------------------
KtdAtcActionExtendPanel::~KtdAtcActionExtendPanel() {
    _layout     = nullptr;
    _labelTitle = nullptr;

    // not use
    parameter = nullptr; // not use

    // release
    KTDelete(ui);
}
//--------------------------------------------------------
KtCode KtdAtcActionExtendPanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("Config Files"));
    KtwBasePanel::setMinimumHeight(TOOL_EXPAND_HEIGHT);
    KtwBasePanel::setBaseSize(TOOL_EXPAND_WIDTH, TOOL_EXPAND_HEIGHT);
    KtwBasePanel::setIcon("ktd-receiver-toolbar-tool.svg"); // icon
    KtCode code = KtwBasePanel::build();                    // build

    //     add a center widget as the father of ui
    QWidget* center = new QWidget(this); // initial center
    KtwBasePanel::addWidget(center, 1);  // add to layout
    ui->setupUi(center);                 // initial ui

    // initialComboCurtFolder(); // initial count

    UpdateDialog(); // Update dialog

    // // 主框架
    // QFrame* center = new QFrame(this);
    // KtwBasePanel::addWidget(center, 1); // add to layout
    // center->setMinimumHeight(90);       // TOOL_EXPAND_HEIGHT
    // center->setStyleSheet("background-color:#00BAAD;border:none");

    // // 按钮
    // {
    //     // 主垂直布局
    //     QVBoxLayout* toolButtonLayout = new QVBoxLayout(center);
    //     toolButtonLayout->setSpacing(0);
    //     toolButtonLayout->setContentsMargins(0, 0, 0, 0);

    //     // 第一行按钮
    //     QString s1  = KT_IID_TOOLBAR_KtdAutoCode_ToolExpand1;
    //     char*   iid = KT_IID_TOOLBAR_KtdAutoCode_ToolExpand1;
    //     if (s1.length() < 5) return 123456; // check iid
    //     QFrame* toolButtonFrame1 = new QFrame(this);
    //     toolButtonFrame1->setFixedHeight(30);
    //     // toolbar
    //     KtwActionToolbar* toolbar1 = new KtwActionToolbar(toolButtonFrame1);
    //     // build toolbar by iid
    //     toolbar1->build(iid, KtwActionToolbar::HorizontalIcon);
    //     toolButtonLayout->addWidget(toolButtonFrame1);
    //     // pass action signal
    //     connect(toolbar1, SIGNAL(sendAction(QString, QString)), // br
    //             this, SIGNAL(sendAction(QString, QString)));

    //     // 第二行按钮
    //     s1  = KT_IID_TOOLBAR_KtdAutoCode_ToolExpand2;
    //     iid = KT_IID_TOOLBAR_KtdAutoCode_ToolExpand2;
    //     if (s1.length() < 5) return 123457;
    //     QFrame* toolButtonFrame2 = new QFrame(this);
    //     toolButtonFrame2->setFixedHeight(30);
    //     // toolbar
    //     KtwActionToolbar* toolbar2 = new KtwActionToolbar(toolButtonFrame2);
    //     // build toolbar by iid
    //     toolbar2->build(iid, KtwActionToolbar::HorizontalIcon);
    //     toolButtonLayout->addWidget(toolButtonFrame2);
    //     // pass action signal
    //     connect(toolbar2, SIGNAL(sendAction(QString, QString)), // br
    //             this, SIGNAL(sendAction(QString, QString)));

    //     toolButtonLayout->addStretch(1);
    // }

    return 0;
}
//----------------------------------------
void KtdAtcActionExtendPanel::initialComboCurtFolder() {
    // TODO delete
}
//----------------------------------------
void KtdAtcActionExtendPanel::onValueChanged() {
    if (nullptr == parameter) return; // check
    this->UpdateInfos();              // get values
    this->UpdateDialog();             // refresh dialog
    emit valueChanged();              // send signal

    qDebug() << parameter->json(); // for debug values
}
//----------------------------------------
void KtdAtcActionExtendPanel::showMessage(const QString& msg) {
    qDebug() << msg;
}
//-----------------------------------------------
void KtdAtcActionExtendPanel::SetAcceptOnNotifyOfValueChange(bool isConnect) {
    KT_DEBUG_FUNCTION_NAME_QT();

    if (isConnect) {
        connect(ui->comboBoxRecentFolders, SIGNAL(currentIndexChanged(int)), this,
                SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
    }
    else {
        disconnect(ui->comboBoxRecentFolders, 0, 0, 0); // disconnect all
    }
}
//----------------------------------------
void KtdAtcActionExtendPanel::setParameter(KtdAutoCodeParam_spr& smart) {
    parameter = smart;
}
//----------------------------------------
int KtdAtcActionExtendPanel::UpdateDialog() {
    if (nullptr == parameter) return 0;
    KT_DEBUG_FUNCTION_NAME_QT();
    // SetAcceptOnNotifyOfValueChange(false); // disconnect
    //set text
    // SetAcceptOnNotifyOfValueChange(true); // connect

    //=User code here:==========================================
    UpdateSensitivity();

    return 0;
}
//----------------------------------------
int KtdAtcActionExtendPanel::UpdateInfos() {
    if (nullptr == parameter) return 0;

    return 0;
}
//----------------------------------------
void KtdAtcActionExtendPanel::UpdateSensitivity() {
    // TODO: Place your sensitivity and visibility code here.
}

