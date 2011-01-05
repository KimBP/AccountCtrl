/*
 * Budget.h
 *
 *  Created on: 05/01/2011
 *      Author: kbp
 */

#ifndef BUDGET_H_
#define BUDGET_H_

#include "yaml.h"
#include "includes.h"
#include "DataBase.h"

class Budget
{
	struct AccountBudget
	{
		String accountName_;
		float amount_;
		DataBase::AccountType type_;
	};

public:
	Budget();
	virtual ~Budget();

	bool nameSet(String name);
	bool nameGet(String& name) const;

	int size() const { return accounts_.size(); }

	bool add(DataBase::AccountType type, String name, float val);
	bool remove(DataBase::AccountType type, String name);
	bool getByIdx(int idx, DataBase::AccountType *type, String& name, float *val) const;
	bool changeByIdx(int idx, String name, float val);

private:
	int nameClash(DataBase::AccountType type, String name);

private:
	String budgetName_;
	OwnedArray<AccountBudget> accounts_;
	bool polluted_;
};

//YAML::Emitter& operator << (YAML::Emitter& emitter, Account& acc);
YAML::Emitter& operator << (YAML::Emitter& emitter, Budget* budget);

//void operator >> (const YAML::Node& node, Account& acc);
void operator >> (const YAML::Node& node, Budget* budget);


#endif /* BUDGET_H_ */
