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
#include "KtdAtcCodePropertyPanel.h"
#include "KtdAtcConfigFilesPanel.h"
#include "KtdAtcFindReplacePanel.h"
#include "KtdAtcPrimarySideBar.h"
#include "KtwActionToolbar.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcPrimarySideBar::KtdAtcPrimarySideBar(QWidget* parent)
    : QFrame(parent)
    , _mainExpandVLayout(nullptr)
    , _panelConfigFiles(nullptr)
    , _panelFindReplace(nullptr)
    , _panelCodeProperty(nullptr) {
}
//--------------------------------------------------------
KtdAtcPrimarySideBar::~KtdAtcPrimarySideBar() {
    _mainExpandVLayout = nullptr;
    _panelConfigFiles  = nullptr;
    _panelFindReplace  = nullptr;
    _panelCodeProperty = nullptr;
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
    if (_panelConfigFiles) return;                          // only create once
    _panelConfigFiles = new KtdAtcConfigFilesPanel(parent); // new one
    _panelConfigFiles->build();                             // build

    connect(_panelConfigFiles, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    parentLayout->addWidget(_panelConfigFiles); // add to parent layout
}
//-------------------------------------------------------
void KtdAtcPrimarySideBar::initControlLayout(QWidget* parent, QBoxLayout* parentLayout) {
    if (_panelFindReplace) return;                          // only create once
    _panelFindReplace = new KtdAtcFindReplacePanel(parent); // new one
    _panelFindReplace->build();                             // build

    connect(_panelFindReplace, SIGNAL(sendAction(QString, QString)), // br
            this, SIGNAL(sendAction(QString, QString)));

    connect(this, SIGNAL(searchReplace()), _panelFindReplace, SIGNAL(searchReplace()));

    parentLayout->addWidget(_panelFindReplace); // add to parent layout
}
//-------------------------------------------------------
void KtdAtcPrimarySideBar::initPropertyLayout(QWidget* parent, QBoxLayout* parentLayout) {
    if (_panelCodeProperty) return;                           // only create once
    _panelCodeProperty = new KtdAtcCodePropertyPanel(parent); // new one

    _panelCodeProperty->build();                 // build
    parentLayout->addWidget(_panelCodeProperty); // add to parent layout

    // connect change
    connect(_panelCodeProperty, SIGNAL(valueChanged()), this, SLOT(onPanelPropertyChanged()),
            Qt::UniqueConnection); // connect unique
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelActionExtendIsVisible() const {
    return _panelConfigFiles->isVisible();
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelActionExtendNull() const {
    return _panelConfigFiles == nullptr;
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelControlIsVisible() const {
    return _panelFindReplace->isVisible();
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelControlNull() const {
    return _panelFindReplace == nullptr;
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelPropertyIsVisible() const {
    return _panelCodeProperty->isVisible();
}
//-----------------------------------------------------------------
bool KtdAtcPrimarySideBar::isPanelPropertyNull() const {
    return _panelCodeProperty == nullptr;
}
//-----------------------------------------------------------------
void KtdAtcPrimarySideBar::onPanelPropertyChanged() {
    emit panelPropertyChanged();
}
//-----------------------------------------------------------------
KtCode KtdAtcPrimarySideBar::showPanelActionExtend() {
    _panelConfigFiles->show();
    return 0;
}
//-----------------------------------------------------------------
KtCode KtdAtcPrimarySideBar::showPanelControl() {
    _panelFindReplace->show();
    return 0;
}
//-----------------------------------------------------------------
KtCode KtdAtcPrimarySideBar::showPanelProperty() {
    _panelCodeProperty->show();
    return 0;
}
//-----------------------------------------------------------------
KtCode KtdAtcPrimarySideBar::updatePropertyPanel() {
    _panelCodeProperty->UpdateDialog();
    return 0;
}
