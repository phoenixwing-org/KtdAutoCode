/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtdAutoCodeComboBoxDelegate.cpp
 * @version		V1.0
 * @brief		ComboBox Delegate
 */

// Qt
#include <QAbstractItemView>
#include <QComboBox>

// Ktin
#include "KtdAutoCodeComboBoxDelegate.h"

//--------------------------------------------------------------------
KtdAutoCodeComboBoxDelegate::KtdAutoCodeComboBoxDelegate(const QStringList& options,
                                                         QObject*           parent)
    : QStyledItemDelegate(parent)
    , _options(options) {
}
//--------------------------------------------------------------------
KtdAutoCodeComboBoxDelegate::~KtdAutoCodeComboBoxDelegate() {
}
//--------------------------------------------------------------------
QWidget* KtdAutoCodeComboBoxDelegate::createEditor(QWidget*                    parent,
                                                   const QStyleOptionViewItem& option,
                                                   const QModelIndex&          index) const {
    QComboBox* comboBox = new QComboBox(parent);
    comboBox->view()->setMinimumWidth(150); // 设置最小宽度为 150 像素，你可以根据需要调整这个值

    comboBox->addItems(_options);
    return comboBox;
}
//--------------------------------------------------------------------
// void KtdAutoCodeComboBoxDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option,
//                                         const QModelIndex& index) const {
//     QStyleOptionViewItem opt = option;
//     initStyleOption(&opt, index);

//     // 绘制 QComboBox 的下拉小三角
//     QStyleOptionComboBox comboBoxOption;
//     comboBoxOption.rect        = opt.rect;
//     comboBoxOption.currentText = index.data().toString();
//     comboBoxOption.editable    = true;
//     comboBoxOption.state       = QStyle::State_Enabled | QStyle::State_Open;
//     opt.widget->style()->drawComplexControl(QStyle::CC_ComboBox, &comboBoxOption, painter);

//     // 绘制单元格背景和文本
//     QStyledItemDelegate::paint(painter, opt, index);
// }
//--------------------------------------------------------------------
void KtdAutoCodeComboBoxDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const {
    QComboBox* comboBox = qobject_cast<QComboBox*>(editor);
    if (comboBox) {
        comboBox->setCurrentText(index.data().toString());
    }
}
//--------------------------------------------------------------------
void KtdAutoCodeComboBoxDelegate::setModelData(QWidget* editor, QAbstractItemModel* model,
                                               const QModelIndex& index) const {
    QComboBox* comboBox = qobject_cast<QComboBox*>(editor);
    if (comboBox) {
        model->setData(index, comboBox->currentText());
    }
}
