/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtinError.h
 * @version		V1.0
 * @brief		Define the errors
 */

#ifndef KtinError_H
#define KtinError_H

// Qt
#include <QString>

#define KT_ERROR(err, ERR_ENUM, ERR_STR) \
    if (nullptr != (err)) {              \
        (err)->error = ERR_ENUM;         \
        (err)->setErrorString(ERR_STR);  \
    }

struct KtinError {
public:
    /**
     * @brief error definitions
     */
    enum Error {
        NoError = 0,
        FileNotExists,
        FileWithNoPerm,
        ProcessStartFail,
        IOError,
        NetworkError,
        JsonParseError,
        InvalidFileFormat,
        LoadingInProgress,
    };

    // constructors
    explicit KtinError(){};
    KtinError(Error err, QString errStr)
        : error(err)
        , _errorString(errStr){};
    KtinError(Error err)
        : error(err){};
    // destructor
    virtual ~KtinError(){};

    /**
     * @brief holding the enum error
     */
    Error error{NoError};

    /**
     * @brief set the error string
     */
    void setErrorString(const QString& errStr) {
        _errorString = errStr;
    };

    /**
     * @brief get the error string
     */
    QString errorString() const {
        return _errorString;
    };

private:
    QString _errorString{""};
};

#endif
