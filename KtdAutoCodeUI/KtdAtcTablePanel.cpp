/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcTablePanel.cpp
 */

// Qt
#include <QAbstractItemView>
#include <QFrame>
#include <QHeaderView>
#include <QLabel>
#include <QTableView>
#include <QVBoxLayout>

// Kt
#include "KtdActionParam.h"
#include "KtdAtcTablePanel.h"
#include "KtwActionToolbar.h"

// Itf
#include "../KtdAutoCodeItf/public/KtdAutoCodeParam.h"
#include "../KtdAutoCodeItf/public/KtdAutoCodeTableModel.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcTablePanel::KtdAtcTablePanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _centerFrame(nullptr)
    , parameter(nullptr)
    , core(nullptr) {
}
//--------------------------------------------------------
KtdAtcTablePanel::~KtdAtcTablePanel() {
    _layout      = nullptr;
    _labelTitle  = nullptr;
    _centerFrame = nullptr;
    parameter    = nullptr;
    core         = nullptr;
}
//--------------------------------------------------------
KtCode KtdAtcTablePanel::build() {
    if (_centerFrame || !parameter) return 0; // only create once

    //===================================
    // 10. 父类设定
    //===================================
    KtwBasePanel::setTitle(tr("TABLE"));
    KtwBasePanel::setMinimumHeight(150);
    KtwBasePanel::setBaseSize(600, 300);
    // KtwBasePanel::setIcon("cn.kt.doc.AutoCode.Panel.Table.svg"); // icon
    KtCode code = KtwBasePanel::build(); // build

    //===================================
    // 15. 标题区域准备
    QFrame* titleBar = new QFrame(this);
    titleBar->setFixedHeight(35);
    KtwBasePanel::addWidget(titleBar, 0); // add to layout

    // toolbar
    {
        KtwActionToolbar* toolbar = new KtwActionToolbar(titleBar);

        // build toolbar by iid
        toolbar->_toolButtonStyle = Qt::ToolButtonIconOnly;
        KtCode code               = toolbar->build(KT_IID_TOOLBAR_KtdAutoCode_Table,
                                                   KtwActionToolbar::HorizontalIcon); // build

        // pass action signal
        connect(toolbar, SIGNAL(sendAction(QString, QString)), // br
                this, SIGNAL(sendAction(QString, QString)));
    }

    //===================================
    // 20. Table的区域准备
    //===================================
    // 20.1 中心区域
    _centerFrame = new QFrame(this);
    KtwBasePanel::addWidget(_centerFrame, 1); // add to layout
    _centerFrame->setStyleSheet("background-color:#FAFAFA");
    _centerFrame->setMinimumWidth(400);
    // center
    {

        QVBoxLayout* vLayout = new QVBoxLayout(_centerFrame);
        vLayout->setContentsMargins(3, 3, 3, 3);

        _tableView = new QTableView(_centerFrame);
        // setup table view
        if (parameter->spModelMain) {
            _tableView->setModel(parameter->spModelMain.get());
        }
        _tableView->horizontalHeader()->setStretchLastSection(true);
        _tableView->setEditTriggers(QAbstractItemView::AllEditTriggers);
        _tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        _tableView->resizeColumnsToContents(); // 设置所有列宽度自适应内容
        vLayout->addWidget(_tableView);
    }

    return 0;
}
//--------------------------------------------------------------------
void KtdAtcTablePanel::setParameter(const KtdAutoCodeCore_spr& core0) {
    core      = core0;            // set core
    parameter = core0->parameter; // set parameter
}
//----------------------------------------
int KtdAtcTablePanel::UpdateDialog() {
    if (NULL == parameter) return KT_E_POINTER;
    KT_DEBUG_FUNCTION_NAME_QT();

    //===================================
    // 00. 数据准备
    //===================================
    int code = 0; // 错误码

    _tableView->resizeColumnsToContents(); // 设置所有列宽度自适应内容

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
