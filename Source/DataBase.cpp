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
{
}

DataBase::~DataBase() {
	// Don't save here. User might not want it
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
	OwnedArray<Account>& accounts = (RealAccount == accType ? realAccounts : virtAccounts);
	OwnedArray<Account>& closed   = (RealAccount == accType ? closedRealAccounts : closedVirtAccounts);

	Account *acc = getByName(accounts, accountName);
	if (acc == 0)
	{
		return false;
	}

	// Same as 'check all' + 'Remove checked': posts become transaction history
	acc->checkAll();
	acc->removeChecked();

	accounts.removeObject(acc, false);
	if (acc->removedSize() > 0)
	{
		acc->setClosed(true);
		closed.add(acc);
	}
	else
	{
		delete acc;   // No posts: nothing to keep
	}
	dataChanged = true;
	return true;
}

int DataBase::allAccountsSize(AccountType accType) const
{
	if (RealAccount == accType)
	{
		return realAccounts.size() + closedRealAccounts.size();
	}
	return virtAccounts.size() + closedVirtAccounts.size();
}

Account* DataBase::allAccountsGet(AccountType accType, int index) const
{
	const OwnedArray<Account>& accounts = (RealAccount == accType ? realAccounts : virtAccounts);
	const OwnedArray<Account>& closed   = (RealAccount == accType ? closedRealAccounts : closedVirtAccounts);
	if (index < accounts.size())
	{
		return accounts[index];
	}
	return closed[index - accounts.size()];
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

void DataBase::setDataChanged(bool changed)
{
	dataChanged = changed;
}

bool DataBase::isDataChanged() const
{
	if (dataChanged)
	{
		return true;
	}
	else
	{
		for(int i=0;i < realAccounts.size();i++)
		{
			if (realAccounts[i]->isPolluted())
				return true;
		}
		for(int i=0;i < virtAccounts.size();i++)
		{
			if (virtAccounts[i]->isPolluted())
				return true;
		}
	}
	return false;
}

const Post* DataBase::FindPost(AccountType accType, int transId, const Post* prevPost)
{
	// Searches active accounts, then closed ones (they hold transaction history)
	const Post *post;
	if (!prevPost)
	{
		prevFindAccount_ = -1;
	}
	else if (prevFindAccount_ >= 0)
	{ // Try account it was found in
		post = allAccountsGet(accType, prevFindAccount_)->FindPost(transId, prevPost);
		if (post)
		{
			return post;
		}
	}
	for (int i = prevFindAccount_+1; i < allAccountsSize(accType); i++)
	{
		post = allAccountsGet(accType, i)->FindPost(transId);
		if (post)
		{
			prevFindAccount_ = i;
			return post;
		}
	}
	// Coming here mean nothing found
	prevFindAccount_ = -1;
	return 0;
}

void DataBase::transactionPosts(AccountType accType, unsigned int transId, Array<Post*>& posts) const
{
	for (int i = 0; i < size(accType); i++)
	{
		Account* acc = accountGet(accType, i);
		for (int p = 0; p < acc->size(); p++)
		{
			if (acc->postGet(p)->getTransId() == transId)
			{
				posts.add(acc->postGet(p));
			}
		}
	}
}

bool DataBase::isTransactionOpen(unsigned int transId) const
{
	if (transId == 0)
	{
		return false;
	}
	const AccountType types[] = { RealAccount, VirtualAccount };
	bool found = false;
	for (AccountType accType : types)
	{
		// Closed accounts too: their posts are all removed, so they make the
		// transaction closed
		for (int i = 0; i < allAccountsSize(accType); i++)
		{
			Account* acc = allAccountsGet(accType, i);
			for (int p = 0; p < acc->size(); p++)
			{
				const Post* post = acc->postGet(p);
				if (post->getTransId() == transId)
				{
					if (post->isChecked())
					{
						return false;
					}
					found = true;
				}
			}
			for (int p = 0; p < acc->removedSize(); p++)
			{
				if (acc->removedGet(p)->getTransId() == transId)
				{
					return false;
				}
			}
		}
	}
	return found;
}

bool DataBase::isTransactionEditable(unsigned int transId) const
{
	if (! isTransactionOpen(transId))
	{
		return false;
	}
	Array<Post*> realPosts, virtPosts;
	transactionPosts(RealAccount, transId, realPosts);
	transactionPosts(VirtualAccount, transId, virtPosts);
	int diff = 0;
	for (int i = 0; i < realPosts.size(); i++) diff += realPosts[i]->getValue();
	for (int i = 0; i < virtPosts.size(); i++) diff -= virtPosts[i]->getValue();
	return diff == 0;
}

bool DataBase::applyTransactionEdit(unsigned int transId, const dateObj& date, const Array<PostEdit>& edits)
{
	if (! isTransactionEditable(transId))
	{
		return false;
	}

	// Every current post must be accounted for, and the result must balance
	Array<Post*> current;
	transactionPosts(RealAccount, transId, current);
	transactionPosts(VirtualAccount, transId, current);
	int diff = 0;
	for (int i = 0; i < edits.size(); i++)
	{
		const PostEdit& edit = edits.getReference(i);
		if (edit.post != 0 && ! current.contains(edit.post))
		{
			jassertfalse; // Not a post of this transaction
			return false;
		}
		current.removeFirstMatchingValue(edit.post);
		if (edit.account != 0)
		{
			diff += (edit.accType == RealAccount ? edit.value : -edit.value);
		}
	}
	if (current.size() != 0 || diff != 0)
	{
		return false;
	}

	dateObj postDate(date);
	for (int i = 0; i < edits.size(); i++)
	{
		const PostEdit& edit = edits.getReference(i);
		const bool keep = (edit.value != 0 && edit.account != 0);
		Post* post = edit.post;
		if (post == 0)
		{
			if (! keep)
			{
				continue;
			}
			post = new Post(edit.value, edit.desc, transId, edit.user);
			post->setDate(postDate);
			edit.account->addPost(post);
			continue;
		}
		Account* oldAcc = &post->getAccount();
		if (! keep)
		{
			oldAcc->deletePost(post);
			continue;
		}
		if (edit.account != oldAcc)
		{
			oldAcc->releasePost(post);
			post->setValue(edit.value);
			edit.account->addPost(post);
		}
		else
		{
			// Kept in place, so the account's list keeps its order
			oldAcc->setPostValue(post, edit.value);
		}
		post->setUser(edit.user);
		post->setDesc(edit.desc);
		post->setDate(postDate);
	}
	dataChanged = true;

	// Posts may have been deleted: views holding them must reload now,
	// before anything repaints
	listeners.call(&Listener::postsChanged);
	return true;
}

bool DataBase::load()
{
    std::ifstream fin(dataFile.toUTF8());

    //DBG("Loading <"+dataFile+">");
    YAML::Parser parser(fin);
    YAML::Node doc;
    parser.GetNextDocument(doc);

    // First find config if it exist
	double version = 0;
    for(int i=0; i < doc.size(); i++)
    {
    	if (doc[i]["Type"]=="Configurations")
    	{
    		doc[i]["Version"] >> version;
    		if (doc[i].FindValue("TransactionId"))
    		{
    			doc[i]["TransactionId"] >> transactionId;
    		}
    		break;
    	}
    }
   	for(int i=0;i < doc.size();i++)
   	{
   		if(doc[i].FindValue("Accounts"))
   		{
			const YAML::Node& accNodes = doc[i]["Accounts"];
			for(int j=0; j < accNodes.size();j++)
			{
				Account *acc = new Account(version < 0.42);
				accNodes[j] >> acc;
				if (doc[i]["Type"]=="Real")
				{
					realAccounts.add(acc);
				}
				else
				{
					virtAccounts.add(acc);
				}
			}
   		}
   		// Since file version 0.51: closed accounts, kept next to the active ones
   		if(doc[i].FindValue("Closed"))
   		{
			const YAML::Node& accNodes = doc[i]["Closed"];
			for(int j=0; j < accNodes.size();j++)
			{
				Account *acc = new Account(version < 0.42);
				accNodes[j] >> acc;
				acc->setClosed(true);
				if (doc[i]["Type"]=="Real")
				{
					closedRealAccounts.add(acc);
				}
				else
				{
					closedVirtAccounts.add(acc);
				}
			}
   		}
   	}

	// Never hand out a transaction id that is already in use, e.g. when the
	// file has no TransactionId entry. Removed posts count too: their
	// transaction still exists as history.
	for (auto group : { &realAccounts, &virtAccounts, &closedRealAccounts, &closedVirtAccounts })
	{
		for (Account* acc : *group)
		{
			for (int p = 0; p < acc->size(); p++)
			{
				transactionId = jmax(transactionId, acc->postGet(p)->getTransId() + 1);
			}
			for (int p = 0; p < acc->removedSize(); p++)
			{
				transactionId = jmax(transactionId, acc->removedGet(p)->getTransId() + 1);
			}
		}
	}

   	//DBG("Done loading");
	return true;
}

void DataBase::purgeRemoved()
{
	// A transaction is still alive while any of its posts is active or checked
	SortedSet<unsigned int> activeTransIds;
	for (auto group : { &realAccounts, &virtAccounts })
	{
		for (Account* acc : *group)
		{
			for (int p = 0; p < acc->size(); p++)
			{
				activeTransIds.add(acc->postGet(p)->getTransId());
			}
		}
	}
	// Removed posts of transactions that are no longer alive are history nobody needs
	for (auto group : { &realAccounts, &virtAccounts, &closedRealAccounts, &closedVirtAccounts })
	{
		for (Account* acc : *group)
		{
			acc->purgeRemoved(activeTransIds);
		}
	}
	// A closed account with no history left can go for good
	for (auto group : { &closedRealAccounts, &closedVirtAccounts })
	{
		for (int i = group->size() - 1; i >= 0; i--)
		{
			if ((*group)[i]->removedSize() == 0)
			{
				group->remove(i);
			}
		}
	}
}

bool DataBase::save(String version)
{
	purgeRemoved();

	YAML::Emitter out;
	out << YAML::BeginSeq;

	out << YAML::BeginMap;
	out << YAML::Key << "Type";
	out << YAML::Value << "Configurations";
		out << YAML::Key << "Version";
		out << YAML::Value << version.toUTF8();

		out << YAML::Key << "TransactionId";
		out << YAML::Value << transactionId;
	out << YAML::EndMap;

	out << YAML::BeginMap;
	out << YAML::Key << "Type";
	out << YAML::Value << "Real";
	out << YAML::Key <<  "Accounts";
	out << YAML::Value ;
	if (realAccounts.size() == 0)
	{
		// Empty list ("[]"). Writing no value at all breaks the output when
		// another key (Closed) follows.
		out << YAML::Flow << YAML::BeginSeq << YAML::EndSeq;
	}
	else
	{
		out << YAML::BeginSeq;
		for (int acc = 0; acc < realAccounts.size(); acc++)
		{
			out << realAccounts[acc];
		}
		out << YAML::EndSeq;
	}
	if (closedRealAccounts.size() > 0)
	{
		out << YAML::Key << "Closed";
		out << YAML::Value << YAML::BeginSeq;
		for (int acc = 0; acc < closedRealAccounts.size(); acc++)
		{
			out << closedRealAccounts[acc];
		}
		out << YAML::EndSeq;
	}
	out << YAML::EndMap;

	out << YAML::BeginMap;
	out << YAML::Key << "Type";
	out << YAML::Value << "Virtual";

	out << YAML::Key <<  "Accounts";
	out << YAML::Value ;
	if (virtAccounts.size() == 0)
	{
		// Empty list ("[]"). Writing no value at all breaks the output when
		// another key (Closed) follows.
		out << YAML::Flow << YAML::BeginSeq << YAML::EndSeq;
	}
	else
	{
		out << YAML::BeginSeq;
		for (int acc = 0; acc < virtAccounts.size(); acc++)
		{
			out << virtAccounts[acc];
		}
		out << YAML::EndSeq;
	}
	if (closedVirtAccounts.size() > 0)
	{
		out << YAML::Key << "Closed";
		out << YAML::Value << YAML::BeginSeq;
		for (int acc = 0; acc < closedVirtAccounts.size(); acc++)
		{
			out << closedVirtAccounts[acc];
		}
		out << YAML::EndSeq;
	}
	out << YAML::EndMap;
	out << YAML::EndSeq;

    // Output emitter to file (and std out)
	std::cout << out.c_str() << std::endl;
	std::ofstream fout(dataFile.toUTF8()) ;
	fout << out.c_str()  << std::endl;
	fout.close();
	dataChanged = false;
	for (int i = 0; i < realAccounts.size(); i++)
		realAccounts[i]->unpollute();
	for (int i = 0; i < virtAccounts.size(); i++)
		virtAccounts[i]->unpollute();

	return true;
}


Account* DataBase::accountGet(AccountType accType,int index) const
{
	if (index < 0)
	{
		return NULL;
	}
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

int DataBase::accountGroupBalance(AccountType accType) const
{
	int sum=0;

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

/*
 *  Static data
 */
DataBase* DataBase::Create(String dataFile) {
	DataBase* tmp = new DataBase;
	tmp->dataFile = dataFile;
	if (tmp->dataFile == "")
	{
		tmp->dataFile = "data.yml";
	}
	tmp->load();
	return tmp;
}

void DataBase::Destroy(DataBase* inst) {
	delete inst;
}
