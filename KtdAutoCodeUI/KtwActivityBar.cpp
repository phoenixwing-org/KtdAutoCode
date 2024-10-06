/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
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

    // icon
    // QIcon icon1;
    // QSize size1 = QSize(16, 16);
    // icon1.addFile(":/icon/cn.kt.doc.logo.svg", size1);
    // // QLabel* label = new QLabel();

    QLabel* label = new QLabel(this);
    label->setObjectName(QString::fromUtf8("label"));
    label->setPixmap(QPixmap(QString::fromUtf8(":/icon/cn.kt.doc.logo.svg")));
    // QLabel* icon_label = new QLabel();
    // icon_label->setFixedSize(24, 24);
    // icon_label->set(QPixmap(Ktd::getPathImage(_icon))); // 设置图标路径
    // icon_label->setStyleSheet("border: none;");

    layout->addWidget(toolbar);
    layout->addStretch();
    layout->addWidget(label);
    layoutV->addLayout(layout);

    // 垂直方向空间
    QSpacerItem* spacer = new QSpacerItem(0, 0, QSizePolicy::Fixed, QSizePolicy::Expanding);
    layoutV->addItem(spacer);

    // pass action signal
    connect(toolbar, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    return 0;
}
