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

    if (role == Qt::DisplayRole || role == Qt::EditRole) {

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
Qt::ItemFlags KtdAutoCodeTableModel::flags(const QModelIndex& index) const {
    if (!index.isValid()) return Qt::NoItemFlags;

    return Qt::ItemIsSelectable | Qt::ItemIsEditable | Qt::ItemIsEnabled;
}
//--------------------------------------------------------------------
unique_ptr<KtdAutoCodeItem>& KtdAutoCodeTableModel::getItemByRow(const int row) {
    if (row < 0 || row >= _itemList.size()) throw invalid_argument("Invalid row selected");
    return _itemList.at(row);
}
//--------------------------------------------------------------------
KtdAutoCodeModelBackend& KtdAutoCodeTableModel::getModelBackend() {
    return _itemList;
}
//--------------------------------------------------------------------
void KtdAutoCodeTableModel::setModelBackend(KtdAutoCodeModelBackend& tempList) {
    beginResetModel();
    _itemList.clear();
    for (auto&& item : tempList) {
        _itemList.emplace_back(move(item));
    }
    endResetModel();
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
//--------------------------------------------------------------------
bool KtdAutoCodeTableModel::setData(const QModelIndex& index, const QVariant& value, int role) {
    if (!index.isValid() || index.row() >= _itemList.size() || role != Qt::EditRole) {
        return false;
    }

    if (!_itemList.at(index.row())) {
        return false; // null
    }

    // 检出引用
    auto it = std::ref(_itemList.at(index.row()));

    // 根据列索引设置相应的数据
    switch (index.column()) {
    case ColID::NameSuffix:
        it.get()->NameSuffix = value.toString();
        break;
    case ColID::ID:
        it.get()->ID = value.toInt();
        break;
    case ColID::Name:
        it.get()->Name = value.toString();
        break;
    case ColID::ParamString:
        it.get()->ParamString = value.toString();
        break;
    case ColID::DataType:
        it.get()->DataType = value.toString();
        break;
    case ColID::TCKind:
        it.get()->TCKind = value.toString();
        break;
    case ColID::DefaultValue:
        it.get()->DefaultValue = value.toString();
        break;
    case ColID::CATAttrInOut:
        it.get()->CATAttrInOut = value.toString();
        break;
    case ColID::IsList:
        it.get()->IsList = value.toInt();
        break;
    case ColID::IsOnTree:
        it.get()->IsOnTree = value.toInt();
        break;
    case ColID::Component:
        it.get()->Component = value.toString();
        break;
    case ColID::ComponentCount:
        it.get()->ComponentCount = value.toInt();
        break;
    case ColID::IsParamDlg:
        it.get()->IsParamDlg = value.toInt();
        break;
    case ColID::Unit:
        it.get()->Unit = value.toString();
        break;
    case ColID::Author:
        it.get()->Author = value.toString();
        break;
    case ColID::CreateDate:
        it.get()->CreateDate = value.toString();
        break;
    case ColID::Notes:
        it.get()->Notes = value.toString();
        break;
    default:
        return false;
    }

    // 发出数据更改信号
    // emit dataChanged(index, index, {role});
    return true;
}
//--------------------------------------------------------------------
void KtdAutoCodeTableModel::updateModel() {
    beginResetModel();

    endResetModel();
}
