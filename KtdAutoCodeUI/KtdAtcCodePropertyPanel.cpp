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
    KT_INSIDE_LOG();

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
    SetAcceptOnNotifyOfValueChange(false); // disconnect

    // 3, NamePrefix,
    ui->lineEditNamePrefix->setText(parameter->NamePrefix);

    // 4, NameMiddle,
    ui->lineEditNameMiddle->setText(parameter->NameMiddle);

    // 5, NameSpace,
    ui->lineEditNameSpace->setText(parameter->NameSpace);

    // 6, AppendFunction,
    ui->comboBoxAppendFunction->setEditText(parameter->AppendFunction);

    SetAcceptOnNotifyOfValueChange(true); // connect

    //=User code here:==========================================

    UpdateSensitivity();

    return 0;
}
//----------------------------------------
int KtdAtcCodePropertyPanel::UpdateInfos() {
    if (nullptr == parameter) return 0;

    //=User code here:==========================================
    // 3, NamePrefix,
    parameter->NamePrefix = ui->lineEditNamePrefix->text();

    // 4, NameMiddle,
    parameter->NameMiddle = ui->lineEditNameMiddle->text();

    // 5, NameSpace,
    parameter->NameSpace = ui->lineEditNameSpace->text();

    // 6, AppendFunction,
    parameter->AppendFunction = ui->comboBoxAppendFunction->currentText();

    return 0;
}
//----------------------------------------
void KtdAtcCodePropertyPanel::UpdateSensitivity() {
    // TODO: Place your sensitivity and visibility code here.
}
