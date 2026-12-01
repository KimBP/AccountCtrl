/*
 * Account.h
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#ifndef ACCOUNT_H_
#define ACCOUNT_H_

#include "yaml.h"
//#include "includes.h"
#include "Post.h"
#include "DataBase.h"

class DataBase;
class Post;

class Account {
	friend YAML::Emitter& operator << (YAML::Emitter& emitter, Account& acc);
	friend YAML::Emitter& operator << (YAML::Emitter& emitter, Account* acc);
	friend void operator >> (const YAML::Node& node, Account* acc);

public:
    const static int maxBudgetIdx=12;

private:
	String name;                // Name of account
	OwnedArray<Post> postArr;   // Array containing all posts for this account
	int startVal;			// The value at the account without any posts
	int endVal;				// The value when all post values are added to startVal
    bool   polluted_;           // True if account data have changed
    int budget_[maxBudgetIdx];      // Holds a budget value for each month
    bool readDouble;

public:
	Account(bool readDouble);
	Account(String name, int startVal=0);
	virtual ~Account();

	void addPost(Post *post);
	void delPost(Post *post);
	const int endValGet() const;
	const int startValGet() const;

	void nameSet(String name);
	void startValSet(int startVal);

	const String nameGet() const;
	const int size() const;           		// Returns total number of posts

    void checkPost(Post *post); // Checks specified post

    Post *postGet(int index) const ;
    Post* FindPost(int transId, const Post* prevPost = 0) const;

    void removeChecked();

    bool isPolluted() const;
    void pollute();
    void unpollute();

    int getBudget(int idx) const;
    void   setBudget(int idx, int val);
};

//YAML::Emitter& operator << (YAML::Emitter& emitter, Account& acc);
//YAML::Emitter& operator << (YAML::Emitter& emitter, Account* acc);

//void operator >> (const YAML::Node& node, Account& acc);
//void operator >> (const YAML::Node& node, Account* acc);

#endif /* ACCOUNT_H_ */
