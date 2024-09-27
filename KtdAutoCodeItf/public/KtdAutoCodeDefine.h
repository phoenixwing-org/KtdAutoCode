/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2021
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeDefine.h
 */
#ifndef _KtdAutoCodeDefine_H_
#define _KtdAutoCodeDefine_H_

#include "KtCode.h"
#include "KtdAutoCodeItf.h"

// pre-declare
class KtdAutoCodeParam;
class KtdAutoCodeCore;
class KtdAutoCodeView;
class KtdAutoCodeTableModel;
class KtdAutoCodeItem;

// shared pointer of KtdAutoCodeParam
using KtdAutoCodeParam_spr = std::shared_ptr<KtdAutoCodeParam>;

// shared pointer of KtdAutoCodeCore
using KtdAutoCodeCore_spr = std::shared_ptr<KtdAutoCodeCore>;

using KtdAutoCodeTableModel_spr = std::shared_ptr<KtdAutoCodeTableModel>;

using KtdAutoCodeItem_spr = std::shared_ptr<KtdAutoCodeItem>;

/** @brief define IID of command */
#define IID_CMD_KtdAutoCodeCmd "cn.kt.cmd.KtdAutoCodeCmd"

/** @brief define IID of view */
#define IID_VIEW_KtdAutoCodeView "cn.kt.view.KtdAutoCodeView"

namespace KevinCAAParamColID {

/**
 * @brief Item ID enum
 */
enum ColID {
    NameSuffix,
    ID,
    Name,
    ParamString,
    DataType,
    TCKind,
    DefaultValue,
    CATAttrInOut,
    IsList,
    IsOnTree,
    Component,
    ComponentCount,
    IsParamDlg,
    Unit,
    Author,
    CreateDate,
    Notes,
};
} // namespace KevinCAAParamColID

#define KtdAutoCodeItemColCount 17
#endif
