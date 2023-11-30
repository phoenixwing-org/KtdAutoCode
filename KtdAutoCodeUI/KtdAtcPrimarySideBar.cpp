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
#include "KtdAtcActionExtendPanel.h"
#include "KtdAtcControlPanel.h"
#include "KtdAtcPrimarySideBar.h"
#include "KtdAtcPropertyPanel.h"
#include "KtwActionToolbar.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcPrimarySideBar::KtdAtcPrimarySideBar(QWidget* parent)
    : QFrame(parent)
    , _mainExpandVLayout(nullptr)
    , _panelActionExtend(nullptr)
    , _panelTableControl(nullptr)
    , _panelProperty(nullptr) {
}
//--------------------------------------------------------
KtdAtcPrimarySideBar::~KtdAtcPrimarySideBar() {
    _mainExpandVLayout = nullptr;
    _panelActionExtend = nullptr;
    _panelTableControl = nullptr;
    _panelProperty     = nullptr;
}
//--------------------------------------------------------
KtCode KtdAtcPrimarySideBar::build(KtdAtcPropertyParam_spr& smart) {
    if (_mainExpandVLayout) return 0; // only create once

    _mainExpandVLayout = new QVBoxLayout(this);         // main Expand Vertical Layout
    _mainExpandVLayout->setSpacing(0);                  // set space
    _mainExpandVLayout->setContentsMargins(0, 0, 0, 0); // set margin

    initActionExtendLayout(nullptr, _mainExpandVLayout);    // toolExpandLayout module
    initImageControlLayout(nullptr, _mainExpandVLayout);    // imagePropertyLayout module
    initPropertyLayout(nullptr, _mainExpandVLayout, smart); // propertyLayout module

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
    _panelActionExtend = new KtdAtcActionExtendPanel(parent); // new one
    _panelActionExtend->build();                              // build

    connect(_panelActionExtend, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    parentLayout->addWidget(_panelActionExtend); // add to parent layout
}
//-------------------------------------------------------
void KtdAtcPrimarySideBar::initImageControlLayout(QWidget* parent, QBoxLayout* parentLayout) {
    if (_panelTableControl) return;                      // only create once
    _panelTableControl = new KtdAtcControlPanel(parent); // new one
    _panelTableControl->build();                         // build

    connect(_panelTableControl, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    parentLayout->addWidget(_panelTableControl); // add to parent layout
}
//-------------------------------------------------------
void KtdAtcPrimarySideBar::initPropertyLayout(QWidget* parent, QBoxLayout* parentLayout,
                                              KtdAtcPropertyParam_spr& smart) {
    if (_panelProperty) return;                       // only create once
    _panelProperty = new KtdAtcPropertyPanel(parent); // new one
    _panelProperty->setParameter(smart);              // pass param
    _panelProperty->build();                          // build
    parentLayout->addWidget(_panelProperty);          // add to parent layout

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
bool KtdAtcPrimarySideBar::isPanelImageControlIsVisible() const {
    return _panelTableControl->isVisible();
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelImageControlNull() const {
    return _panelTableControl == nullptr;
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
KtCode KtdAtcPrimarySideBar::showPanelImageControl() {
    _panelTableControl->show();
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
