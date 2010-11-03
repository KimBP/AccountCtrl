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

public:
	DataBase();
	virtual ~DataBase();

	int size(AccountType accType);

	bool accountCreate(AccountType accType, String accountName, float startVal=0);

	bool load();

	Account* accountGet(AccountType accType, int index);
	double accountGroupBalance(AccountType accType);

private:
	Account *getByName(OwnedArray<Account> &accArr,String accountName);
};

#endif /* DATABASE_H_ */
