/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeView.cpp
 * @note
 */

// qt
#include <QApplication>
#include <QClipboard>
#include <QDebug>
#include <QDir>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QList>
#include <QSplitter>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>

// Kt
#include "ListKtString.h"

// Ktd
#include "KtdAtcCodePropertyPanel.h"
#include "KtdAtcFindReplacePanel.h"
#include "KtdAtcPrimarySideBar.h"
#include "KtdAtcTablePanel.h"
#include "KtdAutoCodeView.h"
#include "KtwActionToolbar.h"
#include "KtwActivityBar.h"
#include "KtwBasePanel.h"
#include "KtwOutputPanel.h"
#include "KtwToolButton.h"

// KtdAutoCodeItf
#include "../KtdAutoCodeItf/public/KtdAutoCodeParam.h"

// inside
#include "KtinInclude.h"

//------------------------------------------------------
KtdAutoCodeView::KtdAutoCodeView(QWidget* parent)
    : KtdBaseView(parent)
    , parameter(nullptr)
    , core(nullptr)
    , _center(nullptr)
    , _header(nullptr)
    , _footer(nullptr)
    , _activityBar(nullptr)
    , _primarySideBar(nullptr)
    , _panelOutput(nullptr)
    , _panelTable(nullptr) {
    //  KT_DEBUG_FUNCTION_NAME_QT() << "(" << parent << ")";
}
//-------------------------------------------------------
KtdAutoCodeView::~KtdAutoCodeView() {
    // KT_DEBUG_FUNCTION_NAME_QT();
    _center         = nullptr;
    _header         = nullptr;
    _footer         = nullptr;
    _activityBar    = nullptr;
    _primarySideBar = nullptr;
    _panelOutput    = nullptr;
    _panelTable     = nullptr;
    parameter       = nullptr;
    core            = nullptr;
}
//-------------------------------------------------------
int KtdAutoCodeView::build() {
    if (nullptr != _center) return _build;
    KT_DEBUG_FUNCTION_NAME_QT();

    // only create once
    KtdBaseView::_headerHeight = 35;
    KtdBaseView::_footerHeight = 25;

    // header
    {
        _header = new KtdHeader(this); // initial
        _header->setFixedHeight(KtdBaseView::_headerHeight);

        // toolbar
        KtwActionToolbar* toolbar = new KtwActionToolbar(_header);
        toolbar->_iconSize        = QSize(24, 24);
        // toolbar->_toolButtonStyle = 默认有文字

        // build toolbar by iid
        _build = toolbar->build(KT_IID_TOOLBAR_KtdAutoCode_Main); // build actions

        // pass action signal
        connect(toolbar, SIGNAL(sendAction(QString, QString)), // br
                this, SIGNAL(sendAction(QString, QString)));
    }

    // center
    {
        _center = new QWidget(this);
        _center->setStyleSheet("background-color:#F5F5F5");

        // mainLayout
        QHBoxLayout* mainLayout = new QHBoxLayout(_center);
        mainLayout->setSpacing(1);                  // set space
        mainLayout->setContentsMargins(0, 0, 0, 0); // set margin

        //.layout:first column start 侧边栏-左
        initActivityBarLayout(nullptr, mainLayout); // toolActiveLayout module,first column
        //.layout:first column end

        //.layout:second column start 工具栏、图像、属性
        QSplitter* splitter = new QSplitter(_center);
        splitter->setHandleWidth(0);

        _primarySideBar = new KtdAtcPrimarySideBar(splitter);
        _primarySideBar->setObjectName("mainExpandFrame");
        // _primarySideBar->setStyleSheet("QFrame#mainExpandFrame{border:1px solid #6A6A6A}");

        //_primarySideBar->setFixedWidth(TOOL_EXPAND_WIDTH);

        _primarySideBar->build();

        // 获得Panel的指针：
        _panelCodeProperty = _primarySideBar->_panelCodeProperty; // Panel Property
        _panelFindReplace  = _primarySideBar->_panelFindReplace;  // Panel Control
        _panelConfigFiles  = _primarySideBar->_panelConfigFiles;  // Panel Action

        // TODO: 倒过来，view里面创建panel 传递给sideBar

        // 传递指针
        _panelCodeProperty->setParameter(parameter);
        _panelFindReplace->setParameter(parameter);

        connect(_primarySideBar, SIGNAL(sendAction(QString, QString)), // br
                this, SIGNAL(sendAction(QString, QString)));

        connect(_primarySideBar, SIGNAL(panelPropertyChanged()), this,
                SLOT(onPanelPropertyChanged()));

        connect(this, SIGNAL(searchReplace()), _primarySideBar, SIGNAL(searchReplace()));

        splitter->addWidget(_primarySideBar);

        QWidget*     rightWidget = new QWidget(this);            // right widget
        QVBoxLayout* rightLayout = new QVBoxLayout(rightWidget); // main Parse Vertical Layout
        rightLayout->setSpacing(0);                              // space
        rightLayout->setContentsMargins(0, 0, 0, 0);             // margin
        splitter->addWidget(rightWidget);                        // add right

        // 方法一，将布局中的两个控件设置为0：1
        splitter->setStretchFactor(0, 0);
        splitter->setStretchFactor(1, 1);

        // adjust the group list width
        QList<int> sizes;
        sizes << 40 << TOOL_EXPAND_WIDTH;
        splitter->setSizes(sizes);

        mainLayout->addWidget(splitter);

        initTableLayout(this, rightLayout);  // image
        initOutputLayout(this, rightLayout); // law
    }

    // footer
    _footer = new KtdFooter(this);
    _footer->setMessage(tr(" V5.0 2024"));
    _footer->addAction("cn.kt.doc.AutoCode.Panel.Toggle.Primary");
    _footer->addAction("cn.kt.doc.AutoCode.Panel.Toggle.Output");
    connect(_footer, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    // set parent parameter
    KtdBaseView::setHeader(_header); // header
    KtdBaseView::setCenter(_center); // center
    KtdBaseView::setFooter(_footer); // footer
    KtdBaseView::initialLayout();    // layout

    _build = 0;
    return _build;
}
//--------------------------------------------------------------------
void KtdAutoCodeView::closePrimarySideBar() {
    if (!_primarySideBar) return;
    KtCode visibleCount = _primarySideBar->countVisibleFrames();
    if (0 == visibleCount) {
        _primarySideBar->hide();
        emit sendPrimarySideBarHide(true, "noPrimarySideBarButtonSelected");
    }
}
//-------------------------------------------------------
QString KtdAutoCodeView::getIID() const {
    return IID_VIEW_KtdAutoCodeView;
}
//-------------------------------------------------------
void KtdAutoCodeView::initActivityBarLayout(QWidget* parent, QBoxLayout* parentLayout) {
    _activityBar = new KtwActivityBar(parent);      // new activity bar
    _activityBar->setFixedWidth(TOOL_ACTIVE_WIDTH); // set spaceLabel width

    // build toolbar by iid
    _activityBar->build(KT_IID_TOOLBAR_KtdAutoCode_Left);

    // pass action signal
    connect(_activityBar, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    connect(this, SIGNAL(sendPrimarySideBarHide(bool, QString)), // br
            _activityBar, SIGNAL(sendPrimarySideBarHide(bool, QString)));

    parentLayout->addWidget(_activityBar); //.add to parent layout
}
//-------------------------------------------------------
void KtdAutoCodeView::initTableLayout(QWidget* parent, QBoxLayout* parentLayout) {
    if (_panelTable) return;

    //.set sizePolicy
    QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Expanding);
    sizePolicy1.setHorizontalStretch(1);
    sizePolicy1.setRetainSizeWhenHidden(false);

    // only create once
    _panelTable = new KtdAtcTablePanel(parent); // new one
    _panelTable->setParameter(core);            // main params
    _panelTable->build();                       // build
    _panelTable->setSizePolicy(sizePolicy1);
    connect(_panelTable, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    connect(this, SIGNAL(sendDirection(int)), _panelTable, SIGNAL(sendDirection(int)));

    connect(this, SIGNAL(sendInsertItem()), _panelTable, SIGNAL(sendInsertItem()));

    connect(this, SIGNAL(dataTableChanged()), _panelTable, SIGNAL(dataTableChanged()));

    parentLayout->addWidget(_panelTable); // add to parent layout
}
//-------------------------------------------------------
void KtdAutoCodeView::initOutputLayout(QWidget* parent, QBoxLayout* parentLayout) {
    if (_panelOutput) return;                // only create once
    _panelOutput = new KtwOutputPanel(this); // new one
    _panelOutput->build();                   // build
    parentLayout->addWidget(_panelOutput);   // add to parent layout
    _panelOutput->setParameter(parameter);

    connect(_panelOutput, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));
    connect(this, SIGNAL(sendOutputCopy()), this, SLOT(onOutputCopy()));
    connect(this, SIGNAL(sendOutputPaste()), this, SLOT(onOutputPaste()));
    connect(this, SIGNAL(sendOutputClear()), this, SLOT(onOutputClear()));
    connect(this, SIGNAL(sendOutputStr(QString)), this, SLOT(onOutputStr(QString)));
}
// -----------------------------------------------------------------
void KtdAutoCodeView::onErrorDetected(const QString& errStr) {
    showErrorDialog(errStr);
}
//----------------------------------------------------------------
void KtdAutoCodeView::onFooterMessage(const QString& footerStr) {
    _footer->setMessage(footerStr);
}
//-------------------------------------------
void KtdAutoCodeView::onOutputClear() {
    if (parameter) {
        parameter->outputList.clear(); // 清空
    }
    _panelOutput->setTextBox("");
}
//-------------------------------------------
void KtdAutoCodeView::onOutputStr(const QString& outputStr) {
    if ((parameter->ControlOutput & (1 << 0)) == (1 << 0)) {
        parameter->outputList.clear(); // 清空
    }
    _panelOutput->setTextBox(outputStr);
}
//-------------------------------------------
void KtdAutoCodeView::onOutputCopy() {
    QString     text      = _panelOutput->getTextBox();
    QClipboard* clipboard = QApplication::clipboard();
    clipboard->setText(text);
}
//-------------------------------------------
void KtdAutoCodeView::onOutputPaste() {
    QClipboard* clipboard = QApplication::clipboard();
    QString     text      = clipboard->text();
    _panelOutput->setTextBox(text);
}
//-------------------------------------------
void KtdAutoCodeView::onPanelPropertyChanged() {
    KT_DEBUG_FUNCTION_NAME_QT();

    this->updateTablePanel(); // update image area
}
// -----------------------------------------------------------------
void KtdAutoCodeView::showErrorDialog(const QString& errString) {
    QString Message = QString("<html><b>Details:</b> %1 </html>").arg(errString);
    QMessageBox::warning(this, "Error", Message, QMessageBox::Ok);
}
//--------------------------------------------------------------------
void KtdAutoCodeView::toggleActionExtendPanel(QString iid) {
    if (!_primarySideBar) return;
    if (_primarySideBar->isPanelActionExtendNull()) return; // check

    // sub panel is visible, then hide main panel
    // QString iid = "cn.kt.doc.AutoCode.Panel.Project";
    if (_primarySideBar->isPanelActionExtendIsVisible()) {
        _panelConfigFiles->hide();
        if (_primarySideBar->countVisibleFrames() == 0) {
            _primarySideBar->hide();
        }
        emit sendPrimarySideBarHide(true, iid);
    }
    else {
        _panelConfigFiles->show();
        _primarySideBar->showPanelActionExtend(); // show sub panel
        _primarySideBar->show();                  // show main panel
        emit sendPrimarySideBarHide(false, iid);
    }
}
//--------------------------------------------------------------------
void KtdAutoCodeView::toggleControlPanel(QString iid) {
    if (!_primarySideBar) return;
    if (_primarySideBar->isPanelControlNull()) return; // check

    // sub panel is visible, then hide main panel
    if (_primarySideBar->isPanelControlIsVisible()) {
        _panelFindReplace->hide();
        if (_primarySideBar->countVisibleFrames() == 0) {
            _primarySideBar->hide();
        }
        emit sendPrimarySideBarHide(true, iid);
    }
    else {
        _panelFindReplace->show();
        _primarySideBar->showPanelControl(); // show sub panel
        _primarySideBar->show();             // show main panel
        emit sendPrimarySideBarHide(false, iid);
    }
}
//--------------------------------------------------------------------
void KtdAutoCodeView::toggleTablePanel(QString iid) {
    if (!_panelTable) return; // check
    if (_panelTable->isVisible()) {
        emit sendPrimarySideBarHide(true, iid);
    }
    else {
        emit sendPrimarySideBarHide(false, iid);
    }
    _panelTable->setVisible(!_panelTable->isVisible()); // toggle visible
}
//--------------------------------------------------------------------
void KtdAutoCodeView::toggleOutputPanel(QString iid) {
    if (!_panelOutput) return; // check
    if (_panelOutput->isVisible()) {
        emit sendPrimarySideBarHide(true, iid);
    }
    else {
        emit sendPrimarySideBarHide(false, iid);
    }
    _panelOutput->setVisible(!_panelOutput->isVisible()); // toggle visible
}
//-------------------------------------------------------
void KtdAutoCodeView::togglePrimarySideBar() {
    if (!_primarySideBar) return; // check

    if (_primarySideBar->isVisible()) {
        _primarySideBar->hide();
        emit sendPrimarySideBarHide(true, "noPrimarySideBarButtonSelected");
    }
    else {
        _primarySideBar->show();
        // emit sendPrimarySideBarHide(false, iid);
    }
}
//--------------------------------------------------------------------
void KtdAutoCodeView::togglePropertyPanel(QString iid) {
    if (!_primarySideBar) return;
    if (_primarySideBar->isPanelPropertyNull()) return;
    // sub panel is visible, then hide main panel
    if (_primarySideBar->isPanelPropertyIsVisible()) {
        _panelCodeProperty->hide();
        if (_primarySideBar->countVisibleFrames() == 0) {
            _primarySideBar->hide();
        }
        emit sendPrimarySideBarHide(true, iid);
    }
    else {
        _panelCodeProperty->show();
        _primarySideBar->showPanelProperty(); // show sub panel
        _primarySideBar->show();              // show main panel
        emit sendPrimarySideBarHide(false, iid);
    }
}
//---------------------------------------------------------
int KtdAutoCodeView::UpdateDialog() {
    if (!parameter) return KT_E_POINTER;
    KT_DEBUG_FUNCTION_NAME_QT();

    if (!_primarySideBar) return 1234567;

    if (!_primarySideBar->isPanelPropertyNull()) {
        // get value from table
        _primarySideBar->updatePropertyPanel(); // update property area
    }

    if (_panelCodeProperty) _panelCodeProperty->UpdateDialog();

    this->updateTablePanel();      // update image area
    this->updateConfigFilePanel(); // update  Config File panel
    this->UpdateSensitivity();     // update sensitivity
    return 0;
}
//-----------------------------------------------------------------
KtCode KtdAutoCodeView::updateTablePanel() {
    KT_DEBUG_FUNCTION_NAME_QT();
    KtCode code = _panelTable->UpdateDialog();

    return code;
}
//-----------------------------------------------------------------
KtCode KtdAutoCodeView::updateConfigFilePanel() {
    KT_DEBUG_FUNCTION_NAME_QT();
    _panelConfigFiles->setParameter(parameter);
    KtCode code = _panelConfigFiles->UpdateDialog();
    return code;
}
//-----------------------------------------------------------------
int KtdAutoCodeView::UpdateInfos() {
    KT_DEBUG_FUNCTION_NAME_QT();
    return 0;
}
//-----------------------------------------------------------------
void KtdAutoCodeView::UpdateSensitivity() {
}
