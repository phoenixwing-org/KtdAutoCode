/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2021
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeUI.h
 * @version		V1.0
 * @brief       Shared export macro define
 * @details     KtdAutoCodeUI_EXPORTS is defined in MSVC or CMakeLists.txt file.
 * ExportedByKtdAutoCodeUI is used for windows lib
 */
#ifndef _KtdAutoCodeUI_EXPORT_H_
#define _KtdAutoCodeUI_EXPORT_H_
#ifdef _WIN32
#if defined(KtdAutoCodeUI_EXPORTS)
#define ExportedByKtdAutoCodeUI __declspec(dllexport)
#else
#define ExportedByKtdAutoCodeUI __declspec(dllimport)
#endif
#else
#define ExportedByKtdAutoCodeUI
#endif

#endif // _KtdAutoCodeUI_EXPORT_H_
