/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtdAutoCodeCheckBoxDelegate.h
 * @version		V1.0
 * @brief		CheckBox Delegate
 */

#ifndef KtdAutoCodeCheckBoxDelegate_H
#define KtdAutoCodeCheckBoxDelegate_H

// Qt
#include <QStyledItemDelegate>

// Ktd
#include "KtdAutoCodeItf.h"

/**
 * @brief CheckBox Delegate
 */
class ExportedByKtdAutoCodeItf KtdAutoCodeCheckBoxDelegate : public QStyledItemDelegate {
    Q_OBJECT

public:
    /**
     * @brief constructor
     */
    explicit KtdAutoCodeCheckBoxDelegate(QObject* parent = nullptr);

    /**
     * @brief destructor
     */
    virtual ~KtdAutoCodeCheckBoxDelegate();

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

    /**
     * @brief override updateEditorGeometry
     */
    void updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option,
                              const QModelIndex& index) const override;
};

#endif
