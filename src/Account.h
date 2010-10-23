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
	float startVal;				// The value at the account without any accounts
	float startValUnchecked;	// The value at the account after
								// having added checked accounts
	float endVal;				// The value when all account are
public:
	Account(String name, float startVal=0);
	virtual ~Account();

	void addPost(Post *post);
	float endValGet();
	float startValGet();
	float startValUncheckedGet();

	String nameGet();
	int size();

    Post *postGet(int index);
};

#endif /* ACCOUNT_H_ */
