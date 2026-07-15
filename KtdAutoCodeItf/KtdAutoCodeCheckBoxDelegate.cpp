/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtdAutoCodeCheckBoxDelegate.cpp
 * @version		V1.0
 * @brief		CheckBox Delegate
 */

// Qt
#include <QCheckBox>

// Ktin
#include "KtdAutoCodeCheckBoxDelegate.h"

//--------------------------------------------------------------------
KtdAutoCodeCheckBoxDelegate::KtdAutoCodeCheckBoxDelegate(QObject* parent)
    : QStyledItemDelegate(parent) {
}
//--------------------------------------------------------------------
KtdAutoCodeCheckBoxDelegate::~KtdAutoCodeCheckBoxDelegate() {
}
//--------------------------------------------------------------------
QWidget* KtdAutoCodeCheckBoxDelegate::createEditor(QWidget*                    parent,
                                                   const QStyleOptionViewItem& option,
                                                   const QModelIndex&          index) const {
    QCheckBox* CheckBox = new QCheckBox(parent);
    return CheckBox;
}
//--------------------------------------------------------------------
// void KtdAutoCodeCheckBoxDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option,
//                                         const QModelIndex& index) const {
//     QStyleOptionViewItem opt = option;
//     initStyleOption(&opt, index);

//     // 检查复选框的状态
//     Qt::CheckState state = Qt::Unchecked;
//     QVariant       value = index.data(Qt::CheckStateRole).toBool() ? Qt::Checked :
//     Qt::Unchecked; if (value.isValid()) {
//         state = static_cast<Qt::CheckState>(value.toInt());
//     }

//     // 绘制 QCheckBox
//     QStyleOptionButton checkBoxOption;
//     checkBoxOption.state = QStyle::State_Enabled;
//     if (state == Qt::Checked) {
//         checkBoxOption.state |= QStyle::State_On;
//     }
//     checkBoxOption.rect = opt.rect;
//     checkBoxOption.text = index.data(Qt::DisplayRole).toString();

//     // 应用复选框样式
//     opt.widget->style()->drawControl(QStyle::CE_CheckBox, &checkBoxOption, painter);

// 另一种方法
//  QStyleOptionButton checkboxOption;
//  // initStyleOption(&checkboxOption, index);

// // 不显示文本
// checkboxOption.text = QString();

// // 设置复选框的状态
// checkboxOption.state |=
//     index.data(Qt::CheckStateRole).toBool() ? QStyle::State_On : QStyle::State_Off;

// // 设置复选框的绘制区域，简单地使其居中
// QRect checkboxRect = option.rect;
// checkboxRect.setSize(QSize(20, 20)); // 设置复选框大小为 20x20
// checkboxRect.moveCenter(option.rect.center());
// checkboxOption.rect = checkboxRect;

// // 绘制复选框
// QApplication::style()->drawControl(QStyle::CE_CheckBox, &checkboxOption, painter);
//}
//--------------------------------------------------------------------
void KtdAutoCodeCheckBoxDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const {
    bool       checked  = index.model()->data(index, Qt::EditRole).toBool();
    QCheckBox* checkBox = qobject_cast<QCheckBox*>(editor);
    if (checkBox) {
        checkBox->setChecked(checked);
    }
}
//--------------------------------------------------------------------
void KtdAutoCodeCheckBoxDelegate::setModelData(QWidget* editor, QAbstractItemModel* model,
                                               const QModelIndex& index) const {
    QCheckBox* checkBox = qobject_cast<QCheckBox*>(editor);
    if (checkBox) {
        model->setData(index, checkBox->isChecked(), Qt::EditRole);
    }
}
//--------------------------------------------------------------------
void KtdAutoCodeCheckBoxDelegate::updateEditorGeometry(QWidget*                    editor,
                                                       const QStyleOptionViewItem& option,
                                                       const QModelIndex&          index) const {
    editor->setGeometry(option.rect);
}
