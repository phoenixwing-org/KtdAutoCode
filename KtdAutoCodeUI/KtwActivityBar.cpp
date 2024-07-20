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
    toolbar->build(iid, KtwActionToolbar::Vertical,
                   KtwActionToolbar::CheckExclusive); // build toolbar by iid

    // connect(this, SIGNAL(sendPrimarySideBarHide()), // br
    //         toolbar, SIGNAL(sendPrimarySideBarHide()));
    connect(this, SIGNAL(sendPrimarySideBarHide(bool, QString)), toolbar,
            SIGNAL(sendPrimarySideBarHide(bool, QString)));

    layout->addWidget(toolbar);
    layout->addStretch();
    layoutV->addLayout(layout);

    // 垂直方向空间
    QSpacerItem* spacer = new QSpacerItem(0, 0, QSizePolicy::Fixed, QSizePolicy::Expanding);
    layoutV->addItem(spacer);

    // hide button
    QHBoxLayout* layoutH = new QHBoxLayout(); // layout
    layoutH->setSpacing(0);                   // space
    layoutH->setContentsMargins(0, 0, 0, 0);  // margin
    KtwToolButton* hide_button = new KtwToolButton(this);
    hide_button->setIID("cn.kt.doc.AutoCode.PrimarySideBar"); // iid
                                                              // read icon file

    QIcon icon1; // icon
    icon1.addFile(Ktd::getPathImage("cn.kt.doc.AutoCode.Panel.Close.svg"), QSize(24, 24));
    hide_button->setIcon(icon1);
    hide_button->setStyleSheet(
        "QToolButton:hover{background:qlineargradient(spread:pad,x1:0,y1:0,radius:0.5,"
        "x2:0,y2:1,stop:0 #F6F6F6,stop:1 #F6F6F6);border-radius:4px;border: 1px solid "
        "#CBCBCB;}QToolButton { border: none; } ");
    layoutH->addWidget(hide_button);
    // layoutH->addStretch();
    layoutV->addLayout(layoutH);

    // layoutV->addStretch();

    // pass action signal
    connect(toolbar, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    QObject::connect(hide_button, &QToolButton::clicked,
                     [ = ]() { emit sendAction(hide_button->getIID()); });

    return 0;
}
