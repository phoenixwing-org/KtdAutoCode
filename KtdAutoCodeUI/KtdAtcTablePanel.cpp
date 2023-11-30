/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcTablePanel.cpp
 */

// Qt
#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>

// Kt
#include "../KtdAutoCodeItf/public/KtdAutoCodeParam.h"
#include "KtdActionParam.h"
#include "KtdAtcPropertyParam.h"
#include "KtdAtcTablePanel.h"


// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcTablePanel::KtdAtcTablePanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _centerFrame(nullptr)
    , parameter(nullptr)
    , core(nullptr)
    , _propParam(nullptr) {
}
//--------------------------------------------------------
KtdAtcTablePanel::~KtdAtcTablePanel() {
    _layout      = nullptr;
    _labelTitle  = nullptr;
    _centerFrame = nullptr;
    parameter    = nullptr;
    core         = nullptr;
    _propParam   = nullptr;
}
//--------------------------------------------------------
KtCode KtdAtcTablePanel::build() {
    if (_centerFrame) return 0; // only create once

    //===================================
    // 10. 父类设定
    //===================================
    KtwBasePanel::setTitle(tr("Table"));
    KtwBasePanel::setMinimumHeight(150);
    KtwBasePanel::setBaseSize(600, 300);
    KtwBasePanel::setIcon("ktd-receiver-toolbar-image.svg"); // icon
    KtCode code = KtwBasePanel::build();                     // build

    //===================================
    // 20. 绘图的区域准备
    //===================================
    // 20.1 中心区域
    _centerFrame = new QFrame(this);
    KtwBasePanel::addWidget(_centerFrame, 1); // add to layout
    _centerFrame->setStyleSheet("background-color:#FAFAFA");
    _centerFrame->setMinimumWidth(400);

    return 0;
}
//------------------------------------------------------------
void KtdAtcTablePanel::calculateSize() {
    KT_DEBUG_FUNCTION_NAME_QT();

    // 10. 传递参数
}
//----------------------------------------
void KtdAtcTablePanel::resizeEvent(QResizeEvent* event) {
    UpdateDialog(); // 可选自动修改大小
}
//--------------------------------------------------------------------
void KtdAtcTablePanel::resizeWidget() {
    KT_DEBUG_FUNCTION_NAME_QT();

    QRect rect; // 临时变量
}
//--------------------------------------------------------------------
void KtdAtcTablePanel::setParameter(const KtdAutoCodeCore_spr& core0) {
    core       = core0;                // set core
    parameter  = core0->parameter;     // set parameter
    _propParam = parameter->propParam; // set sub parameter
}
//----------------------------------------
int KtdAtcTablePanel::UpdateDialog() {
    if (NULL == parameter) return KT_E_POINTER;
    KT_DEBUG_FUNCTION_NAME_QT();

    //===================================
    // 00. 数据准备
    //===================================
    int code = 0; // 错误码

    return 0;
}
//------------------------------------------------------------------
KtCode KtdAtcTablePanel::updateImageSource() {
    KT_DEBUG_FUNCTION_NAME_QT();

    return 0;
}
//----------------------------------------
int KtdAtcTablePanel::UpdateInfos() {
    return 0;
}
//----------------------------------------
void KtdAtcTablePanel::UpdateSensitivity() {
    // Place your sensitivity and visibility code here.
}
