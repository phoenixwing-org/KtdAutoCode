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

#include "ui_KtdAtcSearchReplaceFrame.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcFindReplacePanel::KtdAtcFindReplacePanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _title1()
    , ui(new Ui::KtdAtcSearchReplaceFrame)
    , parameter(nullptr) {
}
//--------------------------------------------------------
KtdAtcFindReplacePanel::~KtdAtcFindReplacePanel() {
    _layout     = nullptr;
    _labelTitle = nullptr;

    // not use
    parameter = nullptr; // not use

    // release
    KTDelete(ui);
}
//--------------------------------------------------------
KtCode KtdAtcFindReplacePanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("Search & Replace"));
    KtwBasePanel::setMinimumHeight(IAMGE_PROPERTY_HEIGHT);
    KtwBasePanel::setBaseSize(IAMGE_PROPERTY_WIDTH, IAMGE_PROPERTY_HEIGHT);
    KtwBasePanel::setIcon("ktd-receiver-toolbar-control.svg"); // icon
    KtCode code = KtwBasePanel::build();                       // build

    // add apply button
    //  QPushButton* btn = new QPushButton(tr("Apply"));
    //  btn->setFixedSize(80, 45);

    // add layout
    // KtwBasePanel::addWidget(btn,0);

    // add a center widget as the father of ui
    QWidget* center = new QWidget(this); // initial center
    KtwBasePanel::addWidget(center, 1);  // add to layout
    ui->setupUi(center);                 // initial ui

    UpdateDialog(); // Update dialog
    return 0;
}
//--------------------------------------------------------
// KtCode KtdAtcFindReplacePanel::build() {
//     if (_windowLayout) return 0; // only create once

//     KtwBasePanel::setTitle(tr("Search & Replace"));
//     KtwBasePanel::setMinimumHeight(IAMGE_PROPERTY_HEIGHT);
//     KtwBasePanel::setBaseSize(IAMGE_PROPERTY_WIDTH, IAMGE_PROPERTY_HEIGHT);
//     KtwBasePanel::setIcon("ktd-receiver-toolbar-control.svg"); // icon
//     KtCode code = KtwBasePanel::build();                       // build

//     // 主框架
//     QFrame* center = new QFrame(this);
//     center->setFixedHeight(IAMGE_PROPERTY_HEIGHT);
//     KtwBasePanel::addWidget(center, 1); // add to layout
//     center->setStyleSheet("background-color:#00BAAD;border:none");
//     // 按钮
//     {
//         // label垂直布局
//         QVBoxLayout* labelLayout = new QVBoxLayout();
//         labelLayout->setContentsMargins(5, 2, 0, 0);
//         // // label
//         // QLabel* labelShow = new QLabel();
//         // labelShow->setFixedHeight(20); // set spaceLabel height
//         // labelShow->setFixedWidth(IAMGE_PROPERTY_WIDTH / 3.5);
//         // labelShow->setStyleSheet(
//         //     "vertical-align: top;background-color: transparent;border: 0px solid #6A6A6A");
//         // labelShow->setText("show/hide:");
//         // labelLayout->addWidget(labelShow);
//         // labelLayout->addStretch(1);
//         // labelShow->hide();

//         // 按钮构建
//         // 按钮主垂直布局
//         QVBoxLayout* vLayout = new QVBoxLayout();
//         vLayout->setSpacing(5);
//         vLayout->setContentsMargins(0, 5, 0, 0);

//         // // 第一行按钮
//         // QString s1  = KT_IID_TOOLBAR_KtdAutoCode_Control1;
//         // char*   iid = KT_IID_TOOLBAR_KtdAutoCode_Control1;
//         // if (s1.length() < 5) return 123456; // check iid
//         // QHBoxLayout* h1Layout = new QHBoxLayout();
//         // // toolbar
//         // KtwActionToolbar* toolbar1 = new KtwActionToolbar(this);
//         // // build toolbar by iid
//         // toolbar1->build(iid, KtwActionToolbar::HorizontalText);
//         // h1Layout->addWidget(toolbar1);
//         // h1Layout->addStretch(1);
//         // //  pass action signal
//         // connect(toolbar1, SIGNAL(sendAction(QString, QString)), // br
//         //         this, SIGNAL(sendAction(QString, QString)));

//         // // 第二行按钮
//         // s1  = KT_IID_TOOLBAR_KtdAutoCode_Control2;
//         // iid = KT_IID_TOOLBAR_KtdAutoCode_Control2;
//         // if (s1.length() < 5) return 123456; // check iid
//         // QHBoxLayout* h2Layout = new QHBoxLayout();
//         // // toolbar
//         // KtwActionToolbar* toolbar2 = new KtwActionToolbar(this);
//         // // build toolbar by iid
//         // toolbar2->build(iid, KtwActionToolbar::HorizontalText);
//         // h2Layout->addWidget(toolbar2);
//         // h2Layout->addStretch(1);
//         // // pass action signal
//         // connect(toolbar2, SIGNAL(sendAction(QString, QString)), // br
//         //         this, SIGNAL(sendAction(QString, QString)));

//         // vLayout->addLayout(h1Layout);
//         // vLayout->addLayout(h2Layout);
//         // vLayout->addStretch(1);

//         // 次水平布局
//         QHBoxLayout* hLayout = new QHBoxLayout();
//         hLayout->addLayout(labelLayout);
//         hLayout->addLayout(vLayout);
//         hLayout->addStretch(1);

//         // 主垂直布局
//         QVBoxLayout* imagePropertyLayout = new QVBoxLayout(center);
//         imagePropertyLayout->setSpacing(0);                  // space
//         imagePropertyLayout->setContentsMargins(0, 0, 0, 0); // margin
//         imagePropertyLayout->addLayout(hLayout);
//     }

//     return 0;
// }
//----------------------------------------
void KtdAtcFindReplacePanel::onValueChanged() {
    if (nullptr == parameter) return; // check
    this->UpdateInfos();              // get values
    this->UpdateDialog();             // refresh dialog
    emit valueChanged();              // send signal

    qDebug() << parameter->json(); // for debug values
}
//----------------------------------------
void KtdAtcFindReplacePanel::showMessage(const QString& msg) {
    qDebug() << msg;
}
//-----------------------------------------------
void KtdAtcFindReplacePanel::SetAcceptOnNotifyOfValueChange(bool isConnect) {
    KT_DEBUG_FUNCTION_NAME_QT();

    if (isConnect) {
        //     connect(ui->comboBoxRecentFolders, SIGNAL(currentIndexChanged(int)), this,
        //             SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
        //     connect(ui->lineEditNamePrefix, SIGNAL(textChanged(const QString&)), this,
        //             SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
        //     connect(ui->lineEditNameMiddle, SIGNAL(textChanged(const QString&)), this,
        //             SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
        //     connect(ui->lineEditNameSpace, SIGNAL(textChanged(const QString&)), this,
        //             SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
        //     connect(ui->lineEditSearchStr, SIGNAL(textChanged(const QString&)), this,
        //             SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
        //     connect(ui->lineEditReplaceStr, SIGNAL(textChanged(const QString&)), this,
        //             SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
    }
    else {
        //     disconnect(ui->comboBoxAppendFunction, 0, 0, 0); // disconnect all
        //     disconnect(ui->lineEditNamePrefix, 0, 0, 0);     // disconnect all
        //     disconnect(ui->lineEditNameMiddle, 0, 0, 0);     // disconnect all
        //     disconnect(ui->lineEditNameSpace, 0, 0, 0);      // disconnect all
        //     disconnect(ui->lineEditSearchStr, 0, 0, 0);      // disconnect all
        //     disconnect(ui->lineEditReplaceStr, 0, 0, 0);     // disconnect all
    }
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
    ui->checkBoxControlReplace3->setChecked(parameter->ControlReplace & (1 << 3));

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
    if (ui->checkBoxControlReplace3->isChecked()) {
        parameter->ControlReplace = parameter->ControlReplace | (1 << 3);
    }

    return 0;
}
//----------------------------------------
void KtdAtcFindReplacePanel::UpdateSensitivity() {
    // TODO: Place your sensitivity and visibility code here.
}
