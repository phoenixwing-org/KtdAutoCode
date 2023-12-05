/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
 * @author      Kuntai
 * @file        KtdAutoCodeTableModel.cpp
 * @version		V1.0
 * @brief		Model definition of all the managed programs
 */

// std
#include <stdexcept>

// Ktin
#include "KtdAutoCodeTableModel.h"
#include "KtinLoadDelegate.h"

// logging?
#include "KtinInclude.h"

using namespace std;
using namespace KevinCAAParamColID; // 枚举的空间

//--------------------------------------------------------------------
KtdAutoCodeTableModel::KtdAutoCodeTableModel() {
}
//--------------------------------------------------------------------
KtdAutoCodeTableModel::~KtdAutoCodeTableModel() {
}
//--------------------------------------------------------------------
int KtdAutoCodeTableModel::columnCount(const QModelIndex& parent) const {
    Q_UNUSED(parent);
    return 17;
}
//--------------------------------------------------------------------
QVariant KtdAutoCodeTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= _itemList.size()) return QVariant();

    if (!_itemList.at(index.row())) return QVariant(); // null
    // 检出引用
    const auto it = std::ref(_itemList.at(index.row()));

    if (role == Qt::DisplayRole) {

        // clang-format off
        switch (index.column()) {
            case ColID::NameSuffix:     return it.get()->NameSuffix    ; // 1
            case ColID::ID:             return it.get()->ID            ; // 2
            case ColID::Name:           return it.get()->Name          ; // 3
            case ColID::ParamString:    return it.get()->ParamString   ; // 4
            case ColID::DataType:       return it.get()->DataType      ; // 5
            case ColID::TCKind:         return it.get()->TCKind        ; // 6
            case ColID::DefaultValue:   return it.get()->DefaultValue  ; // 7
            case ColID::CATAttrInOut:   return it.get()->CATAttrInOut  ; // 8
            case ColID::IsList:         return it.get()->IsList        ; // 9
            case ColID::IsOnTree:       return it.get()->IsOnTree      ; // 10
            case ColID::Component:      return it.get()->Component     ; // 11
            case ColID::ComponentCount: return it.get()->ComponentCount; // 12
            case ColID::IsParamDlg:     return it.get()->IsParamDlg    ; // 13
            case ColID::Unit:           return it.get()->Unit          ; // 14
            case ColID::Author:         return it.get()->Author        ; // 15
            case ColID::CreateDate:     return it.get()->CreateDate    ; // 16
            case ColID::Notes:          return it.get()->Notes         ; // 17
            default:                    return QVariant();
        }
        // clang-format on
    }
    else if (role == Qt::ToolTipRole) {
        return it.get()->ParamString;
    }
    else {
        return QVariant();
    }
}
//--------------------------------------------------------------------
unique_ptr<KtdAutoCodeItem>& KtdAutoCodeTableModel::getItemByRow(const int row) {
    qDebug() << __FUNCTION__ << "Row selected to launch: " << row;
    if (row < 0 || row >= _itemList.size()) throw invalid_argument("Invalid row selected");
    return _itemList.at(row);
}
//--------------------------------------------------------------------
KtdAutoCodeModelBackend& KtdAutoCodeTableModel::getModelBackend() {
    return _itemList;
}
//--------------------------------------------------------------------
QVariant KtdAutoCodeTableModel::headerData(int section, Qt::Orientation orientation,
                                           int role) const {

    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
        switch (section) {
        case 0:
            return QString(tr("Suffix"));
        case 1:
            return QString(tr("ID"));
        case 2:
            return QString(tr("Title"));
        case 3:
            return QString(tr("Variable"));
        case 4:
            return QString(tr("Data Type"));
        case 5:
            return QString(tr("TCKind"));
        case 6:
            return QString(tr("DefaultValue"));
        case 7:
            return QString(tr("CATAttrInOut"));
        case 8:
            return QString(tr("IsList"));
        case 9:
            return QString(tr("IsOnTree")); // Boolean = False
        case 10:
            return QString(tr("Component")); // String = ""
        case 11:
            return QString(tr("ComponentCount")); // Integer = 0
        case 12:
            return QString(tr("IsParamDlg")); // Boolean = False
        case 13:
            return QString(tr("Unit")); // String = ""
        case 14:
            return QString(tr("Author")); // String = ""
        case 15:
            return QString(tr("CreateDate")); // String = ""
        case 16:
            return QString(tr("Notes")); // String = ""
        default:
            return QString("NA");
        }
    }
    return QVariant();
}
//--------------------------------------------------------------------
void KtdAutoCodeTableModel::loadData() {
    beginResetModel();
    _itemList.clear();
    KtinLoadDelegate::getInstance()->loadModelFromSwap(this);
    endResetModel();
}
//--------------------------------------------------------------------
int KtdAutoCodeTableModel::rowCount(const QModelIndex& parent) const {
    Q_UNUSED(parent);
    return (int)_itemList.size();
}
