/*
 * DataBase.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "DataBase.h"

DataBase::DataBase() : realCnt(0), virtCnt(0)
{
	// TODO Auto-generated constructor stub

}

DataBase::~DataBase() {
	// TODO Auto-generated destructor stub
	while (realCnt)
	{
		delete realAccounts[--realCnt];
	}
	while (virtCnt)
	{
		delete virtAccounts[--virtCnt];
	}
}

int DataBase::realCntGet()
{
	return realCnt;
}
int DataBase::virtCntGet()
{
	return virtCnt;
}

bool DataBase::realAccountCreate(String accountName, float startVal)
{
	if (realCnt < realAbsMax)
	{
		realAccounts[realCnt++]=new Account(accountName, startVal);
		return true;
	}
	return false;
};

bool DataBase::virtAccountCreate(String accountName, float startVal)
{
	if (virtCnt < virtAbsMax)
	{
		virtAccounts[virtCnt++]=new Account(accountName, startVal);
		return true;
	}
	return false;
}

bool DataBase::load()
{
	realAccountCreate("Bank",12354);
	realAccountCreate("Mastercard",-8000);
	realAccountCreate("Jet");

	virtAccountCreate("Forbrug");
	virtAccountCreate("Budget");

	// Setup some fake postings
	realAccounts[0]->addPost(new Post(23456.78,T("Løn"),T("KBP")));
	realAccounts[0]->addPost(new Post(17654.32,T("Løn"),T("LLJ")));
	realAccounts[0]->addPost(new Post(-3456.55,T("Mastercard")));

	realAccounts[1]->addPost(new Post(-123.45,T("DSB"),T("KBP")));
	realAccounts[1]->addPost(new Post(3456.55,T("Indbetalt")));

	realAccounts[1]->addPost(new Post(-455.67,T("Oddervej"),T("KBP")));

	virtAccounts[0]->addPost(new Post(-413.43,T("Mad"),T("KBP")));
	virtAccounts[0]->addPost(new Post(-814.99,T("Mad"),T("LLJ")));
	virtAccounts[0]->addPost(new Post(-123.45,T("Mad"),T("KBP")));

	virtAccounts[1]->addPost(new Post(21000,T("November")));
	virtAccounts[1]->addPost(new Post(-918,T("Varme")));

	return true;
}

Account* DataBase::realAccountGet(int index)
{
	if (index < realCnt)
	{
		return realAccounts[index];
	}
	return NULL;
}
Account* DataBase::virtAccountGet(int index)
{
	if (index < virtCnt)
	{
		return virtAccounts[index];
	}
	return NULL;
}
