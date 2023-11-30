/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcControlPanel.cpp
 */

// Qt
#include <QLabel>
#include <QVBoxLayout>

// Kt
#include "KtdActionParam.h"
#include "KtdAtcControlPanel.h"
#include "KtwActionToolbar.h"
#include "KtwToolButton.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcControlPanel::KtdAtcControlPanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _title1() {
}
//--------------------------------------------------------
KtdAtcControlPanel::~KtdAtcControlPanel() {
    _layout     = nullptr;
    _labelTitle = nullptr;
}
//--------------------------------------------------------
KtCode KtdAtcControlPanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("Code Control"));
    KtwBasePanel::setMinimumHeight(IAMGE_PROPERTY_HEIGHT);
    KtwBasePanel::setBaseSize(IAMGE_PROPERTY_WIDTH, IAMGE_PROPERTY_HEIGHT);
    KtwBasePanel::setIcon("ktd-receiver-toolbar-control.svg"); // icon
    KtCode code = KtwBasePanel::build();                       // build

    // 主框架
    QFrame* center = new QFrame(this);
    center->setFixedHeight(IAMGE_PROPERTY_HEIGHT);
    KtwBasePanel::addWidget(center, 1); // add to layout
    center->setStyleSheet("background-color:#00BAAD;border:none");
    // 按钮
    {
        // label垂直布局
        QVBoxLayout* labelLayout = new QVBoxLayout();
        labelLayout->setContentsMargins(5, 2, 0, 0);
        // label
        QLabel* labelShow = new QLabel();
        labelShow->setFixedHeight(20); // set spaceLabel height
        labelShow->setFixedWidth(IAMGE_PROPERTY_WIDTH / 3.5);
        labelShow->setStyleSheet(
            "vertical-align: top;background-color: transparent;border: 0px solid #6A6A6A");
        labelShow->setText("show/hide:");
        labelLayout->addWidget(labelShow);
        labelLayout->addStretch(1);
        labelShow->hide();

        // 按钮构建
        // 按钮主垂直布局
        QVBoxLayout* vLayout = new QVBoxLayout();
        vLayout->setSpacing(5);
        vLayout->setContentsMargins(0, 5, 0, 0);

        // 第一行按钮
        QString s1  = KT_IID_TOOLBAR_KtdAutoCode_ImageControl1;
        char*   iid = KT_IID_TOOLBAR_KtdAutoCode_ImageControl1;
        if (s1.length() < 5) return 123456; // check iid
        QHBoxLayout* h1Layout = new QHBoxLayout();
        // toolbar
        KtwActionToolbar* toolbar1 = new KtwActionToolbar(this);
        // build toolbar by iid
        toolbar1->build(iid, KtwActionToolbar::HorizontalText);
        h1Layout->addWidget(toolbar1);
        h1Layout->addStretch(1);
        //  pass action signal
        connect(toolbar1, SIGNAL(sendAction(QString, QString)), // br
                this, SIGNAL(sendAction(QString, QString)));

        // 第二行按钮
        s1  = KT_IID_TOOLBAR_KtdAutoCode_ImageControl2;
        iid = KT_IID_TOOLBAR_KtdAutoCode_ImageControl2;
        if (s1.length() < 5) return 123456; // check iid
        QHBoxLayout* h2Layout = new QHBoxLayout();
        // toolbar
        KtwActionToolbar* toolbar2 = new KtwActionToolbar(this);
        // build toolbar by iid
        toolbar2->build(iid, KtwActionToolbar::HorizontalText);
        h2Layout->addWidget(toolbar2);
        h2Layout->addStretch(1);
        // pass action signal
        connect(toolbar2, SIGNAL(sendAction(QString, QString)), // br
                this, SIGNAL(sendAction(QString, QString)));

        vLayout->addLayout(h1Layout);
        vLayout->addLayout(h2Layout);
        vLayout->addStretch(1);

        // 次水平布局
        QHBoxLayout* hLayout = new QHBoxLayout();
        hLayout->addLayout(labelLayout);
        hLayout->addLayout(vLayout);
        hLayout->addStretch(1);

        // 主垂直布局
        QVBoxLayout* imagePropertyLayout = new QVBoxLayout(center);
        imagePropertyLayout->setSpacing(0);                  // space
        imagePropertyLayout->setContentsMargins(0, 0, 0, 0); // margin
        imagePropertyLayout->addLayout(hLayout);
    }

    return 0;
}
