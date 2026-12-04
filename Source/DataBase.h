/*
 * DataBase.h
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 *
 *  The database is created as a simple singleton
 */

#ifndef DATABASE_H_
#define DATABASE_H_

#include "includes.h"
#include "Account.h"
#include "Post.h"
#include "SingletonHolder.h"

class Account;
class Post;

class DataBase {
	friend class SingletonHolder<DataBase, String>;

public:
	typedef enum {
		RealAccount,
		VirtualAccount
	} AccountType ;

	//static DataBase& Instance(String dataFile = T(""));

private:
	OwnedArray<Account> realAccounts;
	OwnedArray<Account> virtAccounts;
    bool dataChanged{false};
    unsigned int transactionId{1}; // Posts without a TransactionId are loaded with 0, so we start at 1
    String dataFile;
    int prevFindAccount_{-1};

    // Private constructors etc to avoid external creation and copying
	DataBase();
	virtual ~DataBase();
	DataBase(const DataBase&);
	DataBase& operator=(const DataBase&);

	//Demand from SingletonHolder
	static DataBase* Create(String dataFile = "");
	static void Destroy(DataBase* inst);

public:

	int size(AccountType accType) const;

	bool accountCreate(AccountType accType, String accountName, float startVal=0);
	bool accountDelete(AccountType accType, String accountName);

	bool load(); // Load database from file
	bool save(String version); // Save database to file
	void purgeRemoved();       // Drop removed posts of fully removed transactions (done by save)

	Account* accountGet(AccountType accType, int index) const;
	int accountGroupBalance(AccountType accType) const;

	bool isDataChanged() const;
	void setDataChanged(bool changed);

	unsigned int nextTransactionId() { unsigned int tmp = transactionId++; return tmp; }

	const Post* FindPost(AccountType accType, int transId, const Post* prevPost = 0);

private:
	Account *getByName(OwnedArray<Account> &accArr,String accountName) const;
};

#define SingletonDataBase SingletonHolder<DataBase, String>

#endif /* DATABASE_H_ */
