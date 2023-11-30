/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcPropertyPanel.cpp
 */

// Qt

// Kt
#include "KtdAtcPropertyPanel.h"
#include "../KtdAutoCodeItf/public/KtdAtcPropertyParam.h"
#include "KtdActionParam.h"
#include "ui_KtdAtcPropertyFrame.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcPropertyPanel::KtdAtcPropertyPanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _title1()
    , ui(new Ui::KtdAtcPropertyFrame)
    , parameter(nullptr) {
}
//--------------------------------------------------------
KtdAtcPropertyPanel::~KtdAtcPropertyPanel() {
    // not release, let Qt to release
    _layout     = nullptr;
    _labelTitle = nullptr;

    // not use
    parameter = nullptr; // not use

    // release
    KTDelete(ui);
}
//--------------------------------------------------------
KtCode KtdAtcPropertyPanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("Code Property"));
    KtwBasePanel::setMinimumHeight(150);
    KtwBasePanel::setBaseSize(600, 300);
    KtwBasePanel::setIcon("ktd-receiver-toolbar-property.svg"); // icon
    KtCode code = KtwBasePanel::build();                        // build

    // add a center widget as the father of ui
    QWidget* center = new QWidget(this); // initial center
    KtwBasePanel::addWidget(center, 1);  // add to layout
    ui->setupUi(center);                 // initial ui

    initialComboImgColorCount(); // initial count

    // 初始化Disp样式的combo
    ui->comboBoxImgDispStyle->addItem(tr("Origin Size"));
    ui->comboBoxImgDispStyle->addItem(tr("Fill"));
    ui->comboBoxImgDispStyle->addItem(tr("Ratio"));

    UpdateDialog(); // Update dialog
    return 0;
}
//----------------------------------------
KtdAtcPropertyParam_spr KtdAtcPropertyPanel::getParameter() {
    return parameter;
}
//----------------------------------------
void KtdAtcPropertyPanel::initialComboImgColorCount() {
    // Initial list
    std::vector<int> valueList;
    valueList.push_back(4);
    valueList.push_back(8);
    valueList.push_back(16);
    valueList.push_back(32);
    valueList.push_back(64);
    valueList.push_back(128);
    valueList.push_back(256);
    valueList.push_back(512);
    valueList.push_back(1024);

    // initial combo
    ui->comboBoxImgColorCount->clear();
    QString title = tr("%1 colors");
    for (size_t i = 0; i < valueList.size(); i++) {
        ui->comboBoxImgColorCount->addItem(title.arg(valueList[ i ]), valueList[ i ]);
    }
}
//----------------------------------------
void KtdAtcPropertyPanel::onValueChanged() {
    if (nullptr == parameter) return; // check
    this->UpdateInfos();              // get values
    this->UpdateDialog();             // refresh dialog
    emit valueChanged();              // send signal

    qDebug() << parameter->json(); // for debug values
}
//----------------------------------------
void KtdAtcPropertyPanel::showMessage(const QString& msg) {
    qDebug() << msg;
}
//-----------------------------------------------
void KtdAtcPropertyPanel::SetAcceptOnNotifyOfValueChange(bool isConnect) {
    KT_DEBUG_FUNCTION_NAME_QT();

    // START KEVIN CAA WIZARD SECTION KtdAtcPropertyParam DIALOG NOTIFY

    // clang-format off

    // 1, ImgDispStyle, NOT SUPPORT, QComboBox, 1

    // 2, ImgColorStyle, NOT SUPPORT, QComboBox, 1

    // 3, ImgColorCount, NO ACTION, QComboBox, 0

    // 4, isRulerVisible, NO ACTION, CheckButton, 0

    // 5, isColorBarVisible, NO ACTION, CheckButton, 0

    // 6, isGridVisible, NO ACTION, CheckButton, 0

    // 7, isImageVisible, NO ACTION, CheckButton, 0

    // 8, isSeriesVisible, NO ACTION, CheckButton, 0

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAtcPropertyParam DIALOG NOTIFY

    if (isConnect) {
        connect(ui->comboBoxImgDispStyle, SIGNAL(currentIndexChanged(int)), this,
                SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
        connect(ui->comboBoxImgColorStyle, SIGNAL(currentIndexChanged(int)), this,
                SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
        connect(ui->comboBoxImgColorCount, SIGNAL(currentIndexChanged(int)), this,
                SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
    }
    else {
        disconnect(ui->comboBoxImgDispStyle, 0, 0, 0);  // disconnect all
        disconnect(ui->comboBoxImgColorStyle, 0, 0, 0); // disconnect all
        disconnect(ui->comboBoxImgColorCount, 0, 0, 0); // disconnect all
    }
}
//----------------------------------------
void KtdAtcPropertyPanel::setParameter(KtdAtcPropertyParam_spr& smart) {
    parameter = smart;
}
//----------------------------------------
int KtdAtcPropertyPanel::UpdateDialog() {
    if (nullptr == parameter) return 0;
    KT_DEBUG_FUNCTION_NAME_QT();
    SetAcceptOnNotifyOfValueChange(false); // disconnect

    //===========================================
    // Kt Auto Code: Param Update QT Dialog
    //===========================================

    // START KEVIN CAA WIZARD SECTION KtdAtcPropertyParam QT UPDATE DIALOG

    // clang-format off

    // 1, ImgDispStyle,
    ui->comboBoxImgDispStyle->setCurrentIndex(parameter->ImgDispStyle);

    // 2, ImgColorStyle,
    ui->comboBoxImgColorStyle->setCurrentIndex(parameter->ImgColorStyle);

    // 3, ImgColorCount, ,NO ACTION, QComboBox,0

    // 4, isRulerVisible, ,NO ACTION, CheckButton,0

    // 5, isColorBarVisible, ,NO ACTION, CheckButton,0

    // 6, isGridVisible, ,NO ACTION, CheckButton,0

    // 7, isImageVisible, ,NO ACTION, CheckButton,0

    // 8, isSeriesVisible, ,NO ACTION, CheckButton,0

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAtcPropertyParam QT UPDATE DIALOG

    SetAcceptOnNotifyOfValueChange(true); // connect

    //=User code here:==========================================

    // 2, ImgColorStyle,
    int index = ui->comboBoxImgColorStyle->findData(parameter->ImgColorStyle);
    if (index < 0) index = 0;                          // correct
    ui->comboBoxImgColorStyle->setCurrentIndex(index); // set index

    // 3, ImgColorCount,
    index = ui->comboBoxImgColorCount->findData(parameter->ImgColorCount);
    if (index < 0) index = 0;                          // correct
    ui->comboBoxImgColorCount->setCurrentIndex(index); // set index

    UpdateSensitivity();

    return 0;
}
//----------------------------------------
int KtdAtcPropertyPanel::UpdateInfos() {
    if (nullptr == parameter) return 0;

    //===========================================
    // Kt Auto Code: Param Update QT param
    //===========================================

    // START KEVIN CAA WIZARD SECTION KtdAtcPropertyParam QT UPDATE INFORS

    // clang-format off

    // 1, ImgDispStyle,
    parameter->ImgDispStyle = ui->comboBoxImgDispStyle->currentIndex();

    // 2, ImgColorStyle,
    parameter->ImgColorStyle = ui->comboBoxImgColorStyle->currentIndex();

    // 3, ImgColorCount, ,NO ACTION, QComboBox,0

    // 4, isRulerVisible, ,NO ACTION, CheckButton,0

    // 5, isColorBarVisible, ,NO ACTION, CheckButton,0

    // 6, isGridVisible, ,NO ACTION, CheckButton,0

    // 7, isImageVisible, ,NO ACTION, CheckButton,0

    // 8, isSeriesVisible, ,NO ACTION, CheckButton,0

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAtcPropertyParam QT UPDATE INFORS

    //=User code here:==========================================

    // 2, ImgColorStyle,
    parameter->ImgColorStyle = ui->comboBoxImgColorStyle->currentData().toInt();

    // 3, ImgColorCount,
    parameter->ImgColorCount = ui->comboBoxImgColorCount->currentData().toInt();
    parameter->correctValues(); // correct

    return 0;
}
//----------------------------------------
void KtdAtcPropertyPanel::UpdateSensitivity() {
    // TODO: Place your sensitivity and visibility code here.
}
