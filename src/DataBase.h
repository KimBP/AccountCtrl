/*
 * DataBase.h
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#ifndef DATABASE_H_
#define DATABASE_H_

#include "includes.h"
#include "Account.h"
#include "Post.h"


class DataBase {
public:
	typedef enum {
		RealAccount,
		VirtualAccount
	} AccountType ;
private:
	OwnedArray<Account> realAccounts;
	OwnedArray<Account> virtAccounts;
    bool dataChanged;
    String currFile;
    unsigned int transactionId;

public:
	DataBase(String dataFile = T("data.yml"));
	virtual ~DataBase();

	int size(AccountType accType) const;

	bool accountCreate(AccountType accType, String accountName, float startVal=0);
	bool accountDelete(AccountType accType, String accountName);

	bool load(); // Load database from file
	bool save(String version); // Save database to file

	Account* accountGet(AccountType accType, int index) const;
	int accountGroupBalance(AccountType accType) const;

	bool isDataChanged() const;
	void setDataChanged(bool changed);

	unsigned int nextTransactionId() { unsigned int tmp = transactionId++; return tmp; }

private:
	Account *getByName(OwnedArray<Account> &accArr,String accountName) const;
};


#endif /* DATABASE_H_ */
