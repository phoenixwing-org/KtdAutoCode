/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtdAutoCodeTableModel.h
 * @version		V1.0
 * @brief		Model definition of all the managed KtdAutoCodeItems
 */

#ifndef KtdAutoCodeTableModel_H
#define KtdAutoCodeTableModel_H

// std
#include <memory>
#include <vector>

// Qt
#include <QAbstractTableModel>
#include <QModelIndex>
#include <QString>
#include <QVariant>

// Ktin
#include "KtdAutoCodeItem.h"

// shorthand
using KtdAutoCodeModelBackend = std::vector<std::unique_ptr<KtdAutoCodeItem>>;
using KtdAutoCodeModelBackendView =
    std::vector<std::reference_wrapper<std::unique_ptr<KtdAutoCodeItem>>>;

/**
 * @brief Model that holding the data of KtdAutoCodeItems for showing in the table view
 */
class ExportedByKtdAutoCodeItf KtdAutoCodeTableModel : public QAbstractTableModel {
public:
    /**
     * @brief constructor
     */
    explicit KtdAutoCodeTableModel();

    /**
     * @brief destructor
     */
    virtual ~KtdAutoCodeTableModel();

    /**
     * @brief Reimplements rowCount() in QAbstractTableModel
     *
     * @param parent Not used
     * @return Row count in the model
     */
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;

    /**
     * @brief Reimplements columnCount() in QAbstractTableModel
     *
     * @param parent Not used
     * @return
     */
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;

    /**
     * @brief Reimplements data() in QAbstractTableModel
     *
     * @param index indicates the cell position to retrieve the data from
     * @param role Only supports DisplayRole
     * @return QVariant
     */
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    /**
     * @brief Reimplements flags() in QAbstractTableModel
     *
     * @param index indicates the cell position to retrieve the data from
     * @return flag:Indicate whether the cell is enabled and optional and editable
     */
    Qt::ItemFlags flags(const QModelIndex& index) const override;

    /**
     * @brief Reimplements headData() in QAbstractTableModel
     *
     * @param section row or column number
     * @param orientation not used
     * @param role not used
     * @return QVariant
     */
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    /**
     * @brief Load the data from the data source and then reset the model
     * @return void
     */
    void loadData();

    /**
     * @brief Reimplements setData() in QAbstractTableModel
     *
     * @param index indicates the cell position to set the data
     * @param value the new value to be set
     * @param role Only supports EditRole
     * @return bool indicating whether the data was set successfully
     */
    bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole) override;

    /**
     * @brief get KtdAutoCodeItem by its row number
     * @param row
     * @return KtdAutoCodeItem
     */
    std::unique_ptr<KtdAutoCodeItem>& getItemByRow(const int row);

    /**
     * @brief Accessor to the backend data holder
     * @return QList
     */
    KtdAutoCodeModelBackend& getModelBackend();

    /**
     * @brief Accessor to the backend data holder
     * @return QList
     */
    void setModelBackend(KtdAutoCodeModelBackend& tempList);

    /**
     * @brief update model
     * @return void
     */
    void updateModel();

private:
    /**
     * @brief holding all the KtdAutoCodeItems
     */
    KtdAutoCodeModelBackend _itemList{};
};

#endif
