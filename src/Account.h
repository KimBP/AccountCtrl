/*
 * Account.h
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#ifndef ACCOUNT_H_
#define ACCOUNT_H_

#include "yaml.h"
#include "includes.h"
#include "Post.h"

class Account {
public:
    const static int maxBudgetIdx=12;

private:
	String name;                // Name of account
	OwnedArray<Post> postArr;   // Array containing all posts for this account
	double startVal;			// The value at the account without any accounts
	double endVal;				// The value when all account values are added to startVal
    bool   polluted_;           // True if account data have changed
    double budget_[maxBudgetIdx];      // Holds a budget value for each month

public:
	Account();
	Account(String name, double startVal=0);
	virtual ~Account();

	void addPost(Post *post);
	const double endValGet() const;
	const double startValGet() const;

	void nameSet(String name);
	void startValSet(double startVal);

	const String nameGet() const;
	const int size() const;           		// Returns total number of posts

    void checkPost(Post *post); // Checks specified post

    Post *postGet(int index) const ;

    void removeChecked();

    bool isPolluted() const;
    void pollute();
    void unpollute();

    double getBudget(int idx) const;
    void   setBudget(int idx, double val);
};

YAML::Emitter& operator << (YAML::Emitter& emitter, Account& acc);
YAML::Emitter& operator << (YAML::Emitter& emitter, Account* acc);

//void operator >> (const YAML::Node& node, Account& acc);
void operator >> (const YAML::Node& node, Account* acc);

#endif /* ACCOUNT_H_ */
