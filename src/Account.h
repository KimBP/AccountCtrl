/*
 * Account.h
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#ifndef ACCOUNT_H_
#define ACCOUNT_H_

#include "includes.h"
#include "Post.h"

class Account {
private:
	String name;                // Name of account
	OwnedArray<Post> postArr;   // Array containing all posts for this account
	double startVal;				// The value at the account without any accounts
	double startValUnchecked;	// The value at the account after
								// having added checked accounts
	double endVal;				// The value when all account are
public:
	Account(String name, double startVal=0);
	virtual ~Account();

	void addPost(Post *post);
	double endValGet();
	double startValGet();
	double startValUncheckedGet();

	String nameGet();
	int size();

    Post *postGet(int index);
};

#endif /* ACCOUNT_H_ */
