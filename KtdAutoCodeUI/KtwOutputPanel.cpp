/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtwOutputPanel.cpp
 */

// Qt
#include <QLabel>
#include <QVBoxLayout>

// Kt
#include "KtdActionParam.h"
#include "KtwOutputPanel.h"

//--------------------------------------------------------
KtwOutputPanel::KtwOutputPanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _title1() {
}
//--------------------------------------------------------
KtwOutputPanel::~KtwOutputPanel() {
    _layout     = nullptr;
    _labelTitle = nullptr;
}
//--------------------------------------------------------
KtCode KtwOutputPanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("Output "));
    KtwBasePanel::setMinimumHeight(150);
    KtwBasePanel::setBaseSize(600, 300);
    KtwBasePanel::setIcon("cn.kt.doc.AutoCode.OutputPanel.svg"); // icon
    KtCode code = KtwBasePanel::build();                         // build

    // 主框架
    QFrame* center = new QFrame(this);
    KtwBasePanel::addWidget(center, 1); // add to layout
    center->setStyleSheet("background-color:#00BAAD;border:none");

    // label TODO: only for debug
    QLabel* spaceLabel = new QLabel(center);
    // spaceLabel->setStyleSheet("background-color:#F5F5F5;border: 1px solid #6A6A6A");

    spaceLabel->setText("out put message");
    spaceLabel->resize(200, 24);
    return 0;
}
