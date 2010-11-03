/*
 * DataBase.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "DataBase.h"

DataBase::DataBase()
{
}

DataBase::~DataBase() {
}

int DataBase::size(AccountType accType)
{
	if (RealAccount == accType)
	{
		return realAccounts.size();
	}
	else
	{
		return virtAccounts.size();
	}
}

bool DataBase::accountCreate(AccountType accType,String accountName, float startVal)
{
	if (RealAccount == accType)
	{
		if (0 == getByName(realAccounts, accountName))
		{
			realAccounts.add(new Account(accountName, startVal));
			return true;
		}
	}
	else
	{
		if (0 == getByName(virtAccounts, accountName))
		{
			virtAccounts.add(new Account(accountName, startVal));
			return true;
		}
	}
	return false;
};

Account *DataBase::getByName(OwnedArray<Account> &accArr,String accountName)
{
	for (int i=0; i < accArr.size(); i++)
	{
		if (accArr[i]->nameGet() == accountName)
		{
			return accArr[i];
		}
	}
	return 0;
}

bool DataBase::load()
{
	accountCreate(RealAccount,"Bank",12354);
	accountCreate(RealAccount,"Mastercard",-8000);
	accountCreate(RealAccount,"Jet");

	accountCreate(VirtualAccount,"Forbrug");
	accountCreate(VirtualAccount,"Budget");

	// Setup some fake postings
	realAccounts[0]->addPost(new Post(23456.78,T("Løn"),T("KBP")));
	realAccounts[0]->addPost(new Post(17654.32,T("Løn"),T("LLJ")));
	realAccounts[0]->addPost(new Post(-100,T("Kvickly"),T("LLJ"),true));
	realAccounts[0]->addPost(new Post(-3456.55,T("Mastercard")));
	realAccounts[0]->addPost(new Post(-100,T("Telmore"),T("KBP"),true));

	realAccounts[1]->addPost(new Post(-123.45,T("DSB"),T("KBP")));
	realAccounts[1]->addPost(new Post(3456.55,T("Indbetalt")));
	realAccounts[1]->addPost(new Post(-455.67,T("Oddervej"),T("KBP")));
	realAccounts[1]->addPost(new Post(-512.13,T("Oddervej"),T("KBP"),true));

	virtAccounts[0]->addPost(new Post(-413.43,T("Mad"),T("KBP")));
	virtAccounts[0]->addPost(new Post(-814.99,T("Mad"),T("LLJ")));
	virtAccounts[0]->addPost(new Post(-123.45,T("Mad"),T("KBP")));

	virtAccounts[1]->addPost(new Post(21000,T("November")));
	virtAccounts[1]->addPost(new Post(-918,T("Varme")));

	return true;
}

Account* DataBase::accountGet(AccountType accType,int index)
{
	if (RealAccount == accType)
	{
		if (index < realAccounts.size())
		{
			return realAccounts[index];
		}
		return NULL;
	}
	else
	{
		if (index < virtAccounts.size())
		{
			return virtAccounts[index];
		}
		return NULL;
	}
}

double DataBase::accountGroupBalance(AccountType accType)
{
	double sum=0;

	if (RealAccount == accType)
	{
		for(int i=0; i<realAccounts.size();i++)
		{
			sum += realAccounts[i]->endValGet();
		}
	}
	else
	{
		for(int i=0; i<virtAccounts.size();i++)
		{
			sum += virtAccounts[i]->endValGet();
		}
	}
	return sum;
}
