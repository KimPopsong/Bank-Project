#include <iostream>
#include <map>
#include <thread>
#include <vector>

#include "Bank.h"
#include "BankWithoutMutex.h"

/////////////////////////////////////////////////////////////////////////

using namespace IDIS;

const int THREAD_NUMBER = 10;
const int LOOP_NUMBER = 100000;
const int MAX_ACCOUNT_NUMBER = 2;

template <class BankType>
void runDeposit(BankType& bk, const std::map<int, std::string>& accs)
{
    std::vector<std::thread> threads;

    for (int i = 0; i < THREAD_NUMBER; ++i)
    {
        threads.emplace_back([&bk, &accs]()
                             {
            for (int j = 0; j < LOOP_NUMBER; ++j)
            {
                for (const auto& account : accs)
                {
                    bk.depositMoney(account.second, 1);
                }
            } });
    }

    for (auto& thread : threads)
    {
        thread.join();
    }
}

template <class BankType>
void runTransferMoney(BankType& bk, const std::map<int, std::string>& accs)
{
    std::vector<std::thread> threads;

   


    

    for (auto& thread : threads)
    {
        thread.join();
    }
}

template <class BankType>
void printAccounts(BankType& bk, const std::map<int, std::string>& accs, std::string title)
{
    std::cout << title << " 계좌" << std::endl;

    for (int i = 1; i <= MAX_ACCOUNT_NUMBER; i++)
    {
        std::cout << i << "번 계좌 잔액 : " << bk.getBalance(accs.at(i)) << std::endl;
    }
}

int main()
{
    Bank bank("뮤텍스 적용 은행", "000000");
    BankWithoutMutex bankWithoutMutex("뮤텍스 미적용 은행", "000001");

    std::map<int, std::string> accounts;
    std::map<int, std::string> accountsWithoutMutex;

    for (int i = 1; i <= MAX_ACCOUNT_NUMBER; i++) // 계좌 개설
    {
        accounts[i] = bank.accountOpen(i, std::string("뮤텍스 적용 계좌") + std::to_string(i));
        accountsWithoutMutex[i] = bankWithoutMutex.accountOpen(i, std::string("뮤텍스 미적용 계좌") + std::to_string(i));
    }

    runDeposit(bank, accounts);                         // 뮤텍스 적용 계좌 입금
    runDeposit(bankWithoutMutex, accountsWithoutMutex); // 뮤텍스 미적용 계좌 입금

    printAccounts(bank, accounts, "Mutex 적용");
    printAccounts(bankWithoutMutex, accountsWithoutMutex, "Mutex 미적용");

    runTransferMoney(bank, accounts);  // 뮤텍스 적용 게좌 송금
    runTransferMoney(bankWithoutMutex, accountsWithoutMutex);  // 뮤텍스 적용 계좌 송금
}