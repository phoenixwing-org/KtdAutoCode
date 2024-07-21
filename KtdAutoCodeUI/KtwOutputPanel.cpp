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

    KtwBasePanel::setTitle(tr("OUTPUT"));
    KtwBasePanel::setMinimumHeight(150);
    KtwBasePanel::setBaseSize(600, 300);
    // KtwBasePanel::setIcon("cn.kt.doc.AutoCode.Panel.Output.svg"); // icon
    KtCode code = KtwBasePanel::build(); // build

    // 主框架
    QFrame* center = new QFrame(this);
    KtwBasePanel::addWidget(center, 1); // add to layout
    center->setStyleSheet("background-color:#00BAAD;border:none");

    // label TODO: only for debug
    QLabel* spaceLabel = new QLabel(center);

    spaceLabel->setText("==>Delete,\
        E:\\workspace\\KTCTestSample\\KTCTestSampleFrm\\IdentityCard\\Objects OK            \
        Delete:E:\\workspace\\KTCTestSample\\KTCTestSampleFrm\\KTCTestSampleCatalog.m\\Objects OK   \
        Delete:E:\\workspace\\KTCTestSample\\KTCTestSampleFrm\\KTCTestSampleUI.m\\Objects OK        \
        Delete:E:\\workspace\\KTCTestSample\\KTCTestSampleInterfaces\\IdentityCard\\Objects OK      \
        Delete:E:\\workspace\\KTCTestSample\\KTCTestSampleInterfaces\\KTCTestSampleItf.m\\Objects OK\
        Delete:E:\\workspace\\KTCTestSample\\KTCTestSampleTlb\\IdentityCard\\Objects OK             \
        Delete:E:\\workspace\\KTCTestSample\\KTCTestSampleTlb\\KTCTestSampleAdn.m\\Objects \
         <=  Delete complete.A total of 7 Objects folders were deleted.==\
             >   <= Delete complete.A total of 0 OBJ files were deleted.");
    spaceLabel->setWordWrap(true);
    spaceLabel->resize(699, 300);
    return 0;
}
