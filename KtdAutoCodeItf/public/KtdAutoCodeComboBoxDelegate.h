/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtdAutoCodeComboBoxDelegate.h
 * @version		V1.0
 * @brief		ComboBox Delegate
 */

#ifndef KtdAutoCodeComboBoxDelegate_H
#define KtdAutoCodeComboBoxDelegate_H

// Qt
#include <QStyledItemDelegate>

// Ktd
#include "KtdAutoCodeItf.h"

/**
 * @brief ComboBox Delegate
 */
class ExportedByKtdAutoCodeItf KtdAutoCodeComboBoxDelegate : public QStyledItemDelegate {
    Q_OBJECT

public:
    /**
     * @brief constructor
     */
    explicit KtdAutoCodeComboBoxDelegate(const QStringList& options, QObject* parent = nullptr);

    /**
     * @brief destructor
     */
    virtual ~KtdAutoCodeComboBoxDelegate();

    /**
     * @brief override createEditor
     */
    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option,
                          const QModelIndex& index) const override;

    /**
     * @brief override paint
     */
    // void paint(QPainter* painter, const QStyleOptionViewItem& option,
    //            const QModelIndex& index) const override;

    /**
     * @brief override setEditorData
     */
    void setEditorData(QWidget* editor, const QModelIndex& index) const override;

    /**
     * @brief override setModelData
     */
    void setModelData(QWidget* editor, QAbstractItemModel* model,
                      const QModelIndex& index) const override;

private:
    QStringList _options;
};

#endif
