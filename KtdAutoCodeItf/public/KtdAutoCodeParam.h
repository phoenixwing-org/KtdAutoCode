/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
 * @author      Kuntai
 * @file        KtdAutoCodeParam.h
 * @version		V1.0
 * @brief		parameter class
 */

#ifndef KtdAutoCodeParam_H
#define KtdAutoCodeParam_H

// Qt
#include <QObject>
#include <QString>
#include <QStringList>

// Kt
#include "KtCoreDefine.h"
#include "KtdAutoCodeDefine.h"
#include "KtdAutoCodeItf.h"
#include "KtinError.h"

// pre-declare
class KtdAutoCodeTableModel;

#define KT_FILE_KtAutoCode_DATA "KtFileItem.json"

/**
 * @brief Class KtdAutoCodeParam
 */
class ExportedByKtdAutoCodeItf KtdAutoCodeParam : public QObject {
    Q_OBJECT;

public:
    /** @brief Standard constructors and destructors */
    KtdAutoCodeParam(QObject* parent = nullptr);
    virtual ~KtdAutoCodeParam();

    /** @brief Copy constructor and equal operator */
    KtdAutoCodeParam(const KtdAutoCodeParam&);
    KtdAutoCodeParam& operator=(const KtdAutoCodeParam&);

public:
    /**
     * @brief cout class members for debug
     * @return void
     */
    void dump(bool printList = true);

    /**
     * @brief create json class
     * @return json string
     */
    QString json() const;

    /**
     * @brief set Debug Data
     */
    void setDebugData();

public:
    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DECLARATION

    // clang-format off

    // @app Kt Auto Code
    // @version 3.4.0, (2024)

    /**
     * @brief Current Folder
     * @author Kuntai
     * @date 2023-12-02
     * @id 1
     */
    QString CurrentFolder;

    /**
     * @brief Current File
     * @author Kevin
     * @date 2023-12-02
     * @id 2
     */
    QString CurrentFile;

    /**
     * @brief Class Prefix String
     * @author Kuntai
     * @date 2023-12-02
     * @id 3
     */
    QString NamePrefix;

    /**
     * @brief Class Middle String
     * @author Kuntai
     * @date 2023-12-02
     * @id 4
     */
    QString NameMiddle;

    /**
     * @brief Name Space
     * @author Kuntai
     * @date 2023-12-02
     * @id 5
     */
    QString NameSpace;

    /**
     * @brief Append Function
     * @author Kuntai
     * @date 2023-12-02
     * @id 6
     */
    QString AppendFunction;

    /**
     * @brief Suffix List
     * @author Kuntai
     * @date 2023-12-02
     * @id 7
     */
    QStringList suffixList;

    /**
     * @brief Search Str
     * @author Kuntai
     * @date 2023-12-02
     * @id 8
     */
    QString SearchStr;

    /**
     * @brief Replace Str
     * @author Kuntai
     * @date 2023-12-02
     * @id 9
     */
    QString ReplaceStr;

    /**
     * @brief Is Single Suffix
     * @author Kuntai
     * @date 2023-12-02
     * @id 10
     */
    int IsSingleSuffix;

    /**
     * @brief Control Replace
     * @author Jane
     * @date 2023-12-24
     * @id 11
     */
    int ControlReplace;

    /**
     * @brief Main Table Model
     * @author Kuntai
     * @date 2023-12-02
     * @id 12
     */
    KtdAutoCodeTableModel_spr spModelMain;

    /**
     * @brief Selected Row
     * @author LinLZ
     * @date 2024-9-16
     * @id 13
     */
    int selectedRow;

    /**
     * @brief Temp Item
     * @author LinLZ
     * @date 2024-9-17
     * @id 14
     */
    KtdAutoCodeItem_spr tempItem;

    /**
     * @brief folder count
     * @author LinLZ
     * @date 2024-9-21
     * @id 15
     */
    int folderCount;

    /**
     * @brief file count
     * @author LinLZ
     * @date 2024-9-21
     * @id 16
     */
    int fileCount;

    /**
     * @brief text count
     * @author LinLZ
     * @date 2024-9-21
     * @id 17
     */
    int textCount;

    /**
     * @brief text counts
     * @author LinLZ
     * @date 2024-9-21
     * @id 18
     */
    int textCounts;

    /**
     * @brief string output
     * @author LinLZ
     * @date 2024-9-21
     * @id 19
     */
    QString stringOutput;

    /**
     * @brief string output folder
     * @author LinLZ
     * @date 2024-9-21
     * @id 20
     */
    QString stringOutputFolder;

    /**
     * @brief string output file
     * @author LinLZ
     * @date 2024-9-21
     * @id 21
     */
    QString stringOutputFile;

    /**
     * @brief string output text
     * @author LinLZ
     * @date 2024-9-21
     * @id 22
     */
    QString stringOutputText;

    /**
     * @brief flag table changed
     * @author LinLZ
     * @date 2024-9-24
     * @id 23
     */
    int flagTableChanged;

    /**
     * @brief Control Output
     * @author LinLZ
     * @date 2024-9-28
     * @id 24
     */
    int ControlOutput;

    /**
     * @brief Output List
     * @author LinLZ
     * @date 2024-9-28
     * @id 25
     */
    QStringList outputList;

    /**
     * @brief Recent Folders
     * @author Kuntai
     * @date 2023-12-02
     * @id 100
     */
    QStringList RecentFolders;

    /**
     * @brief Config file List
     * @author Kuntai
     * @date 2023-12-02
     * @id 101
     */
    QStringList fileList;

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DECLARATION
};
#endif
