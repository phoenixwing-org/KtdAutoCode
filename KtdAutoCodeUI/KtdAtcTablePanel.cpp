/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcTablePanel.cpp
 */

// Qt
#include <QAbstractItemView>
#include <QCheckBox>
#include <QFrame>
#include <QHeaderView>
#include <QLabel>
#include <QTableView>
#include <QVBoxLayout>

// Kt
#include "KtdActionParam.h"
#include "KtdAtcTablePanel.h"
#include "KtdAutoCodeCheckBoxDelegate.h"
#include "KtdAutoCodeComboBoxDelegate.h"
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

    // toolbar
    {
        KtwActionToolbar* toolbar = new KtwActionToolbar(this);
        toolbar->_toolButtonStyle = Qt::ToolButtonIconOnly;
        toolbar->_iconSize        = QSize(20, 20);

        // build toolbar by iid
        code = toolbar->build(KT_IID_TOOLBAR_KtdAutoCode_Table, KtwActionToolbar::HorizontalIcon);
        KtwBasePanel::addTitleWidget(toolbar, 1);

        // pass action signal
        connect(toolbar, &KtwActionToolbar::sendAction,
                [ = ](const QString& iid, const QString& value) {
                    // debug
                    qDebug() << iid << "," << value;
                    emit sendAction(iid, value);
                    // onDataChanged();
                });

        // check box
        QCheckBox* checkBox = new QCheckBox("Modify In File", this);
        KtwBasePanel::addTitleWidget(checkBox, 1);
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

        // 设置ComboBoxDelegate
        KtdAutoCodeComboBoxDelegate* delegateTCKind =
            new KtdAutoCodeComboBoxDelegate({"",
                                             "tk_boolean",
                                             "tk_double",
                                             "tk_string",
                                             "tk_specObject",
                                             "tk_integer",
                                             "tk_null",
                                             "tk_void",
                                             "tk_short",
                                             "tk_char",
                                             "tk_octet",
                                             "tk_any",
                                             "tk_long",
                                             "tk_ushort",
                                             "tk_ulong",
                                             "tk_float",
                                             "tk_except",
                                             "tk_enum",
                                             "tk_sequence",
                                             "tk_objRef",
                                             "tk_TypeCode",
                                             "tk_Principal",
                                             "tk_struct",
                                             "tk_union",
                                             "tk_array",
                                             "tk_alias",
                                             "tk_external",
                                             "tk_list",
                                             "tk_component",
                                             "tk_error",
                                             "tk_techno"},
                                            _tableView);
        _tableView->setItemDelegateForColumn(5, delegateTCKind);

        KtdAutoCodeComboBoxDelegate* delegateCATAttrInOut =
            new KtdAutoCodeComboBoxDelegate({"", "sp_IN", "sp_NEUTRAL", "sp_OUT"}, _tableView);
        _tableView->setItemDelegateForColumn(7, delegateCATAttrInOut);

        KtdAutoCodeComboBoxDelegate* delegateComponent = new KtdAutoCodeComboBoxDelegate(
            {"",          "-CAA Component-", "SelectorList", "CheckButton",    "RadioButton",
             "Spinner",   "Combo",           "PushButton",   "Editor",         "Label",
             "MultiList", "-QT Component-",  "QListWidget",  "QDoubleSpinBox", "QSpinBox",
             "QLineEdit", "QComboBox",       "QRadioButton", "QCheckBox",      "QTableWidget",
             "QTableView"},
            _tableView);
        _tableView->setItemDelegateForColumn(10, delegateComponent);

        // 设置CheckBoxDelegate
        KtdAutoCodeCheckBoxDelegate* delegateIsList = new KtdAutoCodeCheckBoxDelegate(_tableView);
        _tableView->setItemDelegateForColumn(8, delegateIsList);

        KtdAutoCodeCheckBoxDelegate* delegateIsOnTree = new KtdAutoCodeCheckBoxDelegate(_tableView);
        _tableView->setItemDelegateForColumn(9, delegateIsOnTree);

        KtdAutoCodeCheckBoxDelegate* delegateIsParamDlg =
            new KtdAutoCodeCheckBoxDelegate(_tableView);
        _tableView->setItemDelegateForColumn(12, delegateIsParamDlg);

        _tableView->horizontalHeader()->setStretchLastSection(true);
        _tableView->setEditTriggers(QAbstractItemView::AllEditTriggers);
        _tableView->setSelectionBehavior(QAbstractItemView::SelectItems);
        _tableView->resizeColumnsToContents(); // 设置所有列宽度自适应内容
        _tableView->verticalHeader()->setFixedWidth(20);

        SetAcceptOnNotifyOfSelectionChanged(true); // 插入前，没有使用false，但是解决了下述问题
        // 使用下述Lambda函数，会造成model更新后自动选中首行，导致无法正常连续插入多行
        //  connect(_tableView->selectionModel(), &QItemSelectionModel::selectionChanged, [ this
        //  ]() {
        //      QModelIndexList selectedIndexes =
        //      _tableView->selectionModel()->selectedIndexes(); if (!selectedIndexes.isEmpty())
        //      {
        //          _selectedRow           = selectedIndexes.first().row();
        //          parameter->selectedRow = _selectedRow;
        //      }
        //  });

        connect(_tableView->model(), &QAbstractTableModel::dataChanged, this,
                &KtdAtcTablePanel::onDataChanged);

        vLayout->addWidget(_tableView);
    }

    connect(this, SIGNAL(sendDirection(int)), this, SLOT(onDirection(int)), Qt::QueuedConnection);
    connect(this, SIGNAL(sendInsertItem()), this, SLOT(onInsertItem()), Qt::QueuedConnection);
    connect(this, SIGNAL(dataTableChanged()), this, SLOT(onDataChanged()), Qt::QueuedConnection);

    return 0;
}
//--------------------------------------------------------------------
KtCode KtdAtcTablePanel::onDataChanged() {
    if (!parameter) return KT_E_POINTER;
    KT_DEBUG_FUNCTION_NAME_QT();

    parameter->flagTableChanged = 1;
    UpdateDialog();

    return 0;
}
//--------------------------------------------------------------------
KtCode KtdAtcTablePanel::onDirection(int direction) {
    if (!parameter) return KT_E_POINTER;
    KT_DEBUG_FUNCTION_NAME_QT();
    if (_selectedRow > (parameter->spModelMain->rowCount() - 1) || _selectedRow < 0) return 0;
    if (0 == direction && 0 == _selectedRow) return 0;
    if (1 == direction && _selectedRow == (parameter->spModelMain->rowCount() - 1)) return 0;
    if (0 == direction) {
        if (core) {
            core->exchangeData(_selectedRow, _selectedRow - 1);
            _selectedRow--;
        }
    }
    else if (1 == direction) {
        if (core) {
            core->exchangeData(_selectedRow, _selectedRow + 1);
            _selectedRow++;
        }
    }

    return 0;
}
//--------------------------------------------------------------------
KtCode KtdAtcTablePanel::onInsertItem() {
    if (!parameter) return KT_E_POINTER;
    KT_DEBUG_FUNCTION_NAME_QT();
    if (parameter->spModelMain->rowCount() == 0) {
        parameter->selectedRow = 0;
    }
    if ((parameter->selectedRow >= parameter->spModelMain->rowCount() &&
         parameter->selectedRow != 0) ||
        parameter->selectedRow < 0)
        return 0;
    if (core) {
        core->insert(parameter->selectedRow);
        parameter->selectedRow++;
    }
    return 0;
}
//--------------------------------------------------------------------
KtCode KtdAtcTablePanel::onSelectionChanged() {
    QModelIndexList selectedIndexes = _tableView->selectionModel()->selectedIndexes();
    if (!selectedIndexes.isEmpty()) {
        _selectedRow           = selectedIndexes.first().row();
        parameter->selectedRow = _selectedRow;
    }
    return 0;
}
//--------------------------------------------------------------------
void KtdAtcTablePanel::SetAcceptOnNotifyOfSelectionChanged(bool isConnect) {
    KT_DEBUG_FUNCTION_NAME_QT();

    if (isConnect) {
        connect(_tableView->selectionModel(), &QItemSelectionModel::selectionChanged, this,
                &KtdAtcTablePanel::onSelectionChanged, Qt::QueuedConnection);
    }
    else {
        // disconnect(_tableView->selectionModel(), 0, 0, 0); // disconnect all
        disconnect(_tableView->selectionModel(), &QItemSelectionModel::selectionChanged, this,
                   &KtdAtcTablePanel::onSelectionChanged);
    }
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

    KtwBasePanel::setTitle(parameter->CurrentFile);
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
