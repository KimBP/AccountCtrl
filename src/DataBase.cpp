/*
 * DataBase.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "yaml.h"
#include "DataBase.h"
#include <iostream>
#include <fstream>

DataBase::DataBase()
: dataChanged(false)
  , currFile(T("data.yml"))
{
}

DataBase::~DataBase() {
}

int DataBase::size(AccountType accType) const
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
			dataChanged = true;
			return true;
		}
	}
	else
	{
		if (0 == getByName(virtAccounts, accountName))
		{
			virtAccounts.add(new Account(accountName, startVal));
			dataChanged = true;
			return true;
		}
	}
	return false;
};

bool DataBase::accountDelete(AccountType accType, String accountName)
{
	Account *acc;
	if (RealAccount == accType)
	{
		acc = getByName(realAccounts, accountName);
		if (acc != 0)
		{
			realAccounts.removeObject(acc, true);
			dataChanged = true;
			return true;
		}
	}
	else
	{
		acc = getByName(virtAccounts, accountName);
		if (acc != 0)
		{
			virtAccounts.removeObject(acc, true);
			dataChanged = true;
			return true;
		}
	}
	return false;
}

Account *DataBase::getByName(OwnedArray<Account> &accArr,String accountName) const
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

bool DataBase::isDataChanged() const
{
	return dataChanged;
}

bool DataBase::load()
{
	DBG(T("In load"));
    std::ifstream fin(currFile);

    YAML::Parser parser(fin);
	DBG(T("Parsed file"));

    YAML::Node doc;
    parser.GetNextDocument(doc);
   	DBG(T("PARsing a document size ")+ String(doc.size()));

   	for(int i=0;i < doc.size();i++)
   	{
    	DBG(T("Looking at type ")+String(i));
			const YAML::Node& accNodes = doc[i]["Accounts"];
			DBG(T("Created accNodes"));
			for(int j=0; j < accNodes.size();j++)
			{
				DBG(T("Streaming Acc no ")+String(j));
				Account *acc = new Account();
				accNodes[j] >> acc;
				if (doc[i]["Type"]=="Real")
				{
					DBG(T("Adding to real"));

					realAccounts.add(acc);
				}
				else
				{
					DBG(T("Adding to virt"));
					virtAccounts.add(acc);
				}
			}
   	}
	DBG(T("Ending load"));

	accountCreate(RealAccount,"Bank",12354);
	accountCreate(RealAccount,"Mastercard",-8000);
	accountCreate(RealAccount,"Jet");

	accountCreate(VirtualAccount,"Forbrug");
	accountCreate(VirtualAccount,"Budget");
	accountCreate(VirtualAccount,"Kim");
	accountCreate(VirtualAccount,"Lise Lotte");
/*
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

	virtAccounts[2]->addPost(new Post(100,T("Gave til Lise Lotte")));
*/

	return true;
}

bool DataBase::save()
{
	YAML::Emitter out;

	out << YAML::BeginSeq;
	out << YAML::BeginMap;
	out << YAML::Key << "Type";
	out << YAML::Value << "Real";
	//out << YAML::BeginMap;
	out << YAML::Key <<  "Accounts";
	out << YAML::Value ;
	DBG(T("Saving Real accounts"));
	if (realAccounts.size() > 0)
	{
		out << YAML::BeginSeq;
		for (int acc = 0; acc < realAccounts.size(); acc++)
		{
			DBG("Saving account "+String(acc));
			out << realAccounts[acc];
			DBG("Done");
		}
		out << YAML::EndSeq;
	}
	DBG(T("Real acc. saved"));
	out << YAML::EndMap;

	out << YAML::BeginMap;
	out << YAML::Key << "Type";
	out << YAML::Value << "Virtual";

	out << YAML::Key <<  "Accounts";
	out << YAML::Value ;
	DBG(T("Saving Real accounts"));
	if (virtAccounts.size() > 0)
	{
		out << YAML::BeginSeq;
		for (int acc = 0; acc < virtAccounts.size(); acc++)
		{
			DBG("Saving account"+String(acc));
			out << virtAccounts[acc];
			DBG(T("Done"));
		}
		out << YAML::EndSeq;
	}
	out << YAML::EndMap;
	out << YAML::EndSeq;

    // Output emitter to file (and std out)
	std::cout << out.c_str() << std::endl;
	std::ofstream fout(currFile) ;
	fout << out.c_str()  << std::endl;
	fout.close();
	dataChanged = false;

	return true;
}


Account* DataBase::accountGet(AccountType accType,int index) const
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

double DataBase::accountGroupBalance(AccountType accType) const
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
