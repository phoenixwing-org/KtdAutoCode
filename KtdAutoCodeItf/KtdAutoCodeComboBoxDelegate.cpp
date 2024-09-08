/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
 * @author      Kuntai
 * @file        KtdAutoCodeComboBoxDelegate.cpp
 * @version		V1.0
 * @brief		ComboBox Delegate
 */

// Qt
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
    comboBox->addItems(_options);
    return comboBox;
}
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
