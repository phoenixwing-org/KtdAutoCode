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
#include "KtdAtcPropertyParam.h"
#include "KtdAutoCodeDefine.h"
#include "KtdAutoCodeItf.h"
#include "KtinError.h"

// pre-declare
class KtdAutoCodeTableModel;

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
    void dump();
 
    /**
     * @brief create json class
     * @return json string
     */
    QString json() const;
    
    /**
     * @brief load the configurations from the file
     */
    void loadFromFile(KtinError* err = nullptr);

    /**
     * @brief register Read
     *
     */
    void registerRead();

    /**
     * @brief register Write
     *
     */
    void registerWrite();

    /**
     * @brief save the configurations into the file
     */
    void saveToFile(KtinError* err = nullptr);


public:
    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DECLARATION

    // clang-format off

    // @app Kt Auto Code
    // @version 3.3.3, (2023)

    /**
     * @brief Class Middle String
     * @author Kuntai
     * @date 2023-12-02
     * @id 1
     */
    QString NameMiddle;

    /**
     * @brief Class Prefix String
     * @author Kuntai
     * @date 2023-12-02
     * @id 2
     */
    QString NamePrefix;

    /**
     * @brief Base Dir
     * @author Kuntai
     * @date 2023-12-02
     * @id 3
     */
    QString BaseDir;

    /**
     * @brief Config List
     * @author Kuntai
     * @date 2023-12-02
     * @id 4
     */
    QStringList ConfigList;

    /**
     * @brief Main Table Model
     * @author Kuntai
     * @date 2023-12-02
     * @id 5
     */
    KtdAutoCodeTableModel* ModelMain;

    /**
     * @brief Property Param shared pointer
     * @author Kevin
     * @date 2023-10-05
     * @id 6
     */
    KtdAtcPropertyParam_spr propParam;

    /**
     * @brief File Name
     * @author Kevin
     * @date 2022-10-13
     * @id 7
     */
    QString FileName;

    /**
     * @brief File Path
     * @author Kevin
     * @date 2022-10-13
     * @id 8
     */
    QString FilePath;

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DECLARATION
};
#endif
