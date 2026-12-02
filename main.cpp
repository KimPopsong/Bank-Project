#include <iostream>
#include <map>
#include <thread>
#include <vector>

#include "Bank.h"
#include "BankWithoutMutex.h"

/////////////////////////////////////////////////////////////////////////

using namespace IDIS;

const int THREAD_NUMBER = 10;
const int LOOP_NUMBER = 1000;
const int MAX_ACCOUNT_NUMBER = 2;

template <class BankType>
void runDeposit(BankType& bk, const std::map<int, std::string>& accs)
{
    std::vector<std::thread> threads;

    for (int i = 0; i < THREAD_NUMBER; ++i)
    {
        for (auto& account : accs)
        {
            threads.emplace_back([&bk, &account]()
                                 {
            for (int j = 0; j < LOOP_NUMBER; ++j)
            {
                bk.depositMoney(account.second, 1);
            } });
        }
    }

    for (auto& thread : threads)
    {
        thread.join();
    }
}

template <class BankType>
void runTransferMoney(BankType& bk, const std::string& accountFrom, const std::string& accountTo)
{
    std::vector<std::thread> threads;

    for (int i = 0; i < THREAD_NUMBER; ++i)
    {
        threads.emplace_back([&bk, &accountFrom, &accountTo]()
                             {
            for (int j = 0; j < LOOP_NUMBER; ++j)
            {
                bk.transferMoney(accountFrom, accountTo, 1);
            } });
    }

    for (auto& thread : threads)
    {
        thread.join();
    }
}

template <class BankType>
void runConcurrentTransactions(BankType& bk, const std::string& account1, const std::string& account2)
{
    std::vector<std::thread> threadDeposit;
    std::vector<std::thread> threadWithdraw;
    std::vector<std::thread> threadTransferMoneyFromOneToTwo;
    std::vector<std::thread> threadTransferMoneyFromTwoToOne;

    for (int i = 0; i < THREAD_NUMBER; ++i)
    {
        threadDeposit.emplace_back([&bk, &account1]()
                                   {
            for (int j = 0; j < LOOP_NUMBER; ++j)
            {
                bk.depositMoney(account1, 1);
            } });

        threadWithdraw.emplace_back([&bk, &account1]()
                                    {
            for (int j = 0; j < LOOP_NUMBER; ++j)
            {
                bk.withdrawMoney(account1, 1);
            } });

        threadTransferMoneyFromOneToTwo.emplace_back([&bk, &account1, &account2]()
                                                     {
            for (int j = 0; j < LOOP_NUMBER; ++j)
            {
                bk.transferMoney(account1, account2, 1);
            } });

        threadTransferMoneyFromTwoToOne.emplace_back([&bk, &account2, &account1]()
                                                     {
            for (int j = 0; j < LOOP_NUMBER; ++j)
            {
                bk.transferMoney(account2, account1, 1);
            } });
    }

    for (auto& thread : threadDeposit)
    {
        thread.join();
    }

    for (auto& thread : threadWithdraw)
    {
        thread.join();
    }

    for (auto& thread : threadTransferMoneyFromOneToTwo)
    {
        thread.join();
    }

    for (auto& thread : threadTransferMoneyFromTwoToOne)
    {
        thread.join();
    }
}

template <class BankType>
void printAccounts(BankType& bk, const std::map<int, std::string>& accs, std::string title)
{
    std::cout << "-----------------------------------------" << std::endl;
    std::cout << title << std::endl;

    for (int i = 1; i <= MAX_ACCOUNT_NUMBER; i++)
    {
        std::cout << i << "번 계좌 잔액 : " << bk.getBalance(accs.at(i)) << std::endl;
    }
}

template <class BankType>
void clearAccounts(BankType& bk, const std::map<int, std::string>& accs, int64_t amount)
{
    for (const auto& account : accs)
    {
        int64_t balance = bk.getBalance(account.second);

        if (balance > amount)
        {
            bk.withdrawMoney(account.second, balance - amount);
        }

        else
        {
            bk.depositMoney(account.second, amount - balance);
        }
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

    /////////////////////////////////////////////////////////////////////////

    clearAccounts(bank, accounts, THREAD_NUMBER * LOOP_NUMBER);
    clearAccounts(bankWithoutMutex, accountsWithoutMutex, THREAD_NUMBER * LOOP_NUMBER);

    runDeposit(bank, accounts);                         // 뮤텍스 적용 계좌 입금
    runDeposit(bankWithoutMutex, accountsWithoutMutex); // 뮤텍스 미적용 계좌 입금
    printAccounts(bank, accounts, "Mutex 적용 계좌 입금");
    printAccounts(bankWithoutMutex, accountsWithoutMutex, "Mutex 미적용 계좌 입금");
    std::cout << "=========================================" << std::endl;

    clearAccounts(bank, accounts, THREAD_NUMBER * LOOP_NUMBER);
    clearAccounts(bankWithoutMutex, accountsWithoutMutex, THREAD_NUMBER * LOOP_NUMBER);

    runTransferMoney(bank, accounts[1], accounts[2]);                                     // 뮤텍스 적용 계좌 송금
    runTransferMoney(bankWithoutMutex, accountsWithoutMutex[1], accountsWithoutMutex[2]); // 뮤텍스 적용 계좌 송금
    printAccounts(bank, accounts, "Mutex 적용 계좌 송금(1번 -> 2번)");
    printAccounts(bankWithoutMutex, accountsWithoutMutex, "Mutex 미적용 계좌 송금(1번 -> 2번)");
    std::cout << "=========================================" << std::endl;

    clearAccounts(bank, accounts, THREAD_NUMBER * LOOP_NUMBER);
    clearAccounts(bankWithoutMutex, accountsWithoutMutex, THREAD_NUMBER * LOOP_NUMBER);

    runConcurrentTransactions(bank, accounts[1], accounts[2]);
    runConcurrentTransactions(bankWithoutMutex, accountsWithoutMutex[1], accountsWithoutMutex[2]);
    printAccounts(bank, accounts, "Mutex 적용 계좌 복합 테스트");
    printAccounts(bankWithoutMutex, accountsWithoutMutex, "Mutex 미적용 계좌 복합 테스트");
    std::cout << "=========================================" << std::endl;
}