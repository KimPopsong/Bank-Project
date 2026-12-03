#ifndef IDIS_BANK_WITHOUT_MUTEX_H
#define IDIS_BANK_WITHOUT_MUTEX_H

/////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.  //<--- 반드시 추가 할 것.
#if defined(_MSC_VER) && (_MSC_VER >= 1020) //<--- 반드시 추가 할 것.
#pragma once                                //<--- 반드시 추가 할 것.
#endif                                      //<--- 반드시 추가 할 것.

#include <cstdint>
#include <map>
#include <string>

#include "BankAccountWithoutMutex.h"

/////////////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace IDIS
{

    class BankWithoutMutex
    {
        /**
         @name 생성 및 소멸.
         */
        //@{
    public:
        /**
         기본 생성자.
        */
        BankWithoutMutex() = delete;

        /**
         매개변수가 있는 생성자
        */
        BankWithoutMutex(std::string bankName, std::string bankCode) : _bankName(bankName), _bankCode(bankCode) {};

        /**
         복사 생성자.
         @param myObj 복사할 원본.
         */
        BankWithoutMutex(const BankWithoutMutex& myObj) = delete;
        BankWithoutMutex& operator=(const BankWithoutMutex& myObj) = delete;

        /**
         소멸자.
         */
        virtual ~BankWithoutMutex() = default;
        //@}

        /**
         @name 속성.
         */
        //@{
    private:
        std::string _bankName;
        std::string _bankCode;
        std::map<std::string, BankAccountWithoutMutex> _accounts;
        std::string makeAccountNumber();

    public:
        std::int64_t getBalance(std::string accountNumber) const;
        bool transferMoney(std::string from, std::string to, int64_t amount); // 송금
        bool depositMoney(std::string accountNumber, int64_t amount);         // 입금
        bool withdrawMoney(std::string accountNumber, int64_t amount);        // 출금
        std::string accountOpen(long ownerId, std::string ownerName);         // 계좌 개설
                                                                              //@}
    };

}; // namespace IDIS

/////////////////////////////////////////////////////////////////////////

#endif // _BANK_WITHOUT_MUTEX_H
       //<--- 한줄 띄우고.
       //<--- 한줄 띄우고.
       // <EOF>
       //<--- 한줄 띄우고.
       //<--- 한줄 띄우고.