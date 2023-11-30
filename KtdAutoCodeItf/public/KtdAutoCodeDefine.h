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
class KtdAtcPropertyParam;
class KtdAutoCodeCore;
class KtdAutoCodeView;

// shared pointer of KtdAtcPropertyParam
typedef std::shared_ptr<KtdAtcPropertyParam> KtdAtcPropertyParam_spr;

// shared pointer of KtdAutoCodeParam
typedef std::shared_ptr<KtdAutoCodeParam> KtdAutoCodeParam_spr;

// shared pointer of KtdAutoCodeCore
typedef std::shared_ptr<KtdAutoCodeCore> KtdAutoCodeCore_spr;

/** @brief define IID of command */
#define IID_CMD_KtdAutoCodeCmd "cn.kuntai.cmd.KtdAutoCodeCmd"

/** @brief define IID of view */
#define IID_VIEW_KtdAutoCodeView "cn.kuntai.view.KtdAutoCodeView"

#endif
