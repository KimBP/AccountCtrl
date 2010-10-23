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
private:
    const static int realAbsMax=10;
    const static int virtAbsMax=10;

private:
	Account *realAccounts[realAbsMax];
	Account *virtAccounts[virtAbsMax];

	int realCnt;
	int virtCnt;

public:
	DataBase();
	virtual ~DataBase();

	int realCntGet();
	int virtCntGet();

	bool realAccountCreate(String accountName, float startVal=0);
	bool virtAccountCreate(String accountName, float startVal=0);

	bool load();

	Account* realAccountGet(int index);
	Account* virtAccountGet(int index);
};

#endif /* DATABASE_H_ */
