/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcPrimarySideBar.cpp
 */

// Qt
#include <QFrame>
#include <QObject>
#include <QVBoxLayout>

// Kt
#include "KtdAtcConfigFilesPanel.h"
#include "KtdAtcFindReplacePanel.h"
#include "KtdAtcPrimarySideBar.h"
#include "KtdAtcCodePropertyPanel.h"
#include "KtwActionToolbar.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcPrimarySideBar::KtdAtcPrimarySideBar(QWidget* parent)
    : QFrame(parent)
    , _mainExpandVLayout(nullptr)
    , _panelActionExtend(nullptr)
    , _findReplaceControl(nullptr)
    , _panelProperty(nullptr) {
}
//--------------------------------------------------------
KtdAtcPrimarySideBar::~KtdAtcPrimarySideBar() {
    _mainExpandVLayout = nullptr;
    _panelActionExtend = nullptr;
    _findReplaceControl      = nullptr;
    _panelProperty     = nullptr;
}
//--------------------------------------------------------
KtCode KtdAtcPrimarySideBar::build() {
    if (_mainExpandVLayout) return 0; // only create once

    _mainExpandVLayout = new QVBoxLayout(this);         // main Expand Vertical Layout
    _mainExpandVLayout->setSpacing(0);                  // set space
    _mainExpandVLayout->setContentsMargins(0, 0, 0, 0); // set margin

    initActionExtendLayout(nullptr, _mainExpandVLayout); // toolExpandLayout module
    initControlLayout(nullptr, _mainExpandVLayout);      // imagePropertyLayout module
    initPropertyLayout(nullptr, _mainExpandVLayout);     // propertyLayout module

    _mainExpandVLayout->addStretch(1);

    return 0;
}
//-------------------------------------------------------
KtCode KtdAtcPrimarySideBar::countVisibleFrames() {
    if (!_mainExpandVLayout) return 0; // only create once
    KtCode visibleCount = 0;
    for (int i = 0; i < _mainExpandVLayout->count(); i++) {
        QFrame* frame = qobject_cast<QFrame*>(_mainExpandVLayout->itemAt(i)->widget());
        if (frame && frame->isVisible()) {
            visibleCount++;
        }
    }
    return visibleCount;
}
//-------------------------------------------------------
void KtdAtcPrimarySideBar::initActionExtendLayout(QWidget* parent, QBoxLayout* parentLayout) {
    if (_panelActionExtend) return;                           // only create once
    _panelActionExtend = new KtdAtcConfigFilesPanel(parent); // new one
    _panelActionExtend->build();                              // build

    connect(_panelActionExtend, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    parentLayout->addWidget(_panelActionExtend); // add to parent layout
}
//-------------------------------------------------------
void KtdAtcPrimarySideBar::initControlLayout(QWidget* parent, QBoxLayout* parentLayout) {
    if (_findReplaceControl) return;                      // only create once
    _findReplaceControl = new KtdAtcFindReplacePanel(parent); // new one
    _findReplaceControl->build();                         // build

    connect(_findReplaceControl, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    parentLayout->addWidget(_findReplaceControl); // add to parent layout
}
//-------------------------------------------------------
void KtdAtcPrimarySideBar::initPropertyLayout(QWidget* parent, QBoxLayout* parentLayout) {
    if (_panelProperty) return;                       // only create once
    _panelProperty = new KtdAtcCodePropertyPanel(parent); // new one

    _panelProperty->build();                 // build
    parentLayout->addWidget(_panelProperty); // add to parent layout

    // connect change
    connect(_panelProperty, SIGNAL(valueChanged()), this, SLOT(onPanelPropertyChanged()),
            Qt::UniqueConnection); // connect unique
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelActionExtendIsVisible() const {
    return _panelActionExtend->isVisible();
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelActionExtendNull() const {
    return _panelActionExtend == nullptr;
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelControlIsVisible() const {
    return _findReplaceControl->isVisible();
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelControlNull() const {
    return _findReplaceControl == nullptr;
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelPropertyIsVisible() const {
    return _panelProperty->isVisible();
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelPropertyNull() const {
    return _panelProperty == nullptr;
}
//-----------------------------------------------------------------
void KtdAtcPrimarySideBar::onPanelPropertyChanged() {
    emit panelPropertyChanged();
}
//-----------------------------------------------------------------
KtCode KtdAtcPrimarySideBar::showPanelActionExtend() {
    _panelActionExtend->show();
    return 0;
}
//-----------------------------------------------------------------
KtCode KtdAtcPrimarySideBar::showPanelControl() {
    _findReplaceControl->show();
    return 0;
}
//-----------------------------------------------------------------
KtCode KtdAtcPrimarySideBar::showPanelProperty() {
    _panelProperty->show();
    return 0;
}
//-----------------------------------------------------------------
KtCode KtdAtcPrimarySideBar::updatePropertyPanel() {
    _panelProperty->UpdateDialog();
    return 0;
}
