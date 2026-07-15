/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtwActivityBar.cpp
 */

// Qt
#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QHBoxLayout>
#include <QLabel>
#include <QToolButton>

// Kt
#include "KtwActionToolbar.h"
#include "KtwActivityBar.h"
#include "KtwToolButton.h"

//--------------------------------------------------------
KtwActivityBar::KtwActivityBar(QWidget* parent)
    : QFrame(parent) {
    setStyleSheet("background-color:#FFFFFF;border: 0px");
}
//--------------------------------------------------------
KtwActivityBar::~KtwActivityBar() {
}
//--------------------------------------------------------
KtCode KtwActivityBar::build(const char* iid) {
    // check iid
    QString s1 = iid;
    if (s1.length() < 5 /* TODO 定义一个宏*/) return 123456;

    // 主垂直布局
    QVBoxLayout* layoutV = new QVBoxLayout(this);
    layoutV->setSpacing(0);                  // space
    layoutV->setContentsMargins(0, 0, 0, 0); // margin
    // button layout
    QHBoxLayout* layout = new QHBoxLayout();
    layout->setSpacing(0);                  // space
    layout->setContentsMargins(0, 0, 0, 0); // margin

    // toolbar build
    KtwActionToolbar* toolbar = new KtwActionToolbar(this);
    toolbar->_toolButtonStyle = Qt::ToolButtonIconOnly;
    toolbar->_iconSize        = QSize(32, 32);
    toolbar->build(iid, KtwActionToolbar::Vertical,
                   KtwActionToolbar::CheckExclusive); // build toolbar by iid

    // connect(this, SIGNAL(sendPrimarySideBarHide()), // br
    //         toolbar, SIGNAL(sendPrimarySideBarHide()));
    connect(this, SIGNAL(sendPrimarySideBarHide(bool, QString)), toolbar,
            SIGNAL(sendPrimarySideBarHide(bool, QString)));

    // // logo
    // // 加载原始的 Pixmap
    // QPixmap originalPixmap(":/icon/cn.kt.doc.logo.svg");
    // // 创建一个新的 QPixmap，并将其缩放为指定的大小
    // QPixmap scaledPixmap = originalPixmap.scaled(24, 24, Qt::KeepAspectRatio);

    // QLabel* label = new QLabel(this);
    // label->setObjectName(QString::fromUtf8("label"));
    // label->setPixmap(originalPixmap);

    // add toolbar layout
    layout->addWidget(toolbar);
    layout->addStretch();
    layoutV->addLayout(layout);
    layoutV->addStretch();
    // layoutV->addWidget(label);

    // 垂直方向空间
    QSpacerItem* spacer = new QSpacerItem(0, 0, QSizePolicy::Fixed, QSizePolicy::Expanding);
    layoutV->addItem(spacer);

    // pass action signal
    connect(toolbar, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    return 0;
}
