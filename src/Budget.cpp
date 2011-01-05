/*
 * Budget.cpp
 *
 *  Created on: 05/01/2011
 *      Author: kbp
 */

#include "Budget.h"

Budget::Budget() : budgetName_(0), polluted_(false) {

}

Budget::~Budget() {

}

bool Budget::nameSet(String name)
{
	budgetName_ = name;
	polluted_ = true;
	return true;
}

bool Budget::nameGet(String &name) const
{
	if (String::empty != budgetName_)
	{
		name = budgetName_;
		return true;
	}
	else
	{
		return false;
	}
}


bool Budget::add(DataBase::AccountType type, String name, float val)
{

	if (nameClash(type, name) >= 0) return false;

	struct AccountBudget *accBudget = new struct AccountBudget;
	accBudget->accountName_   = name;
	accBudget->type_   = type;
	accBudget->amount_ = val;

	accounts_.add(accBudget);

	polluted_ = true;
	return true;
}

bool Budget::remove(DataBase::AccountType type, String name)
{
	for(int i = 0; i < accounts_.size(); i++)
	{
		if ((accounts_[i]->accountName_ == name) &&
			(accounts_[i]->type_ == type))
		{ // Found
			accounts_.remove(i,true);
			polluted_ = true;
			return true;
		}
	}
	return false;
}

bool Budget::getByIdx(int idx, DataBase::AccountType* type, String& name, float *val) const
{
	if (idx >= accounts_.size()) return false;

	name = accounts_[idx]->accountName_;
	*val = accounts_[idx]->amount_;
	*type = accounts_[idx]->type_;

	return true;
}

bool Budget::changeByIdx(int idx, String name, float val)
{
	if (idx >= accounts_.size()) return false;
	int clashIdx = nameClash(accounts_[idx]->type_, name);
	if (clashIdx >= 0 && clashIdx != idx) return false;

	accounts_[idx]->accountName_ = name;
	accounts_[idx]->amount_ = val;
	polluted_ = true;
	return true;
}

int Budget::nameClash(DataBase::AccountType type, String name)
{
	for (int i= 0; i < accounts_.size(); i++)
	{
		if ((accounts_[i]->accountName_ == name) &&
			(accounts_[i]->type_ == type))
		{
			return i;
		}
	}

	return -1;
}

/*
YAML::Emitter& operator << (YAML::Emitter& emitter, Budget* budget)
{
	emitter << YAML::BeginMap;
	emitter << YAML::Key <<  "BudgetName";

	emitter << YAML::Value << budget->nameGet().toUTF8();
	if (acc->size() > 0)
	{
		emitter << YAML::Key << "Posts";
		emitter << YAML::Value;
		emitter << YAML::BeginSeq;
			for (int post = 0; post < acc->size(); post++)
			{
				emitter << acc->postGet(post);
			}
		emitter << YAML::EndSeq;
	}
	emitter << YAML::EndMap;
	acc->unpollute();


}

void operator >> (const YAML::Node& node, Budget* budget)
{

}
*/
