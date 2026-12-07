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
	OwnedArray<Post> removedArr; // Posts removed by 'Remove checked'. Their value is
	                             // already in startVal; they are kept only so a
	                             // transaction can still be shown in full, until
	                             // every post of the transaction has been removed.
	int startVal;			// The value at the account without any posts
	int endVal;				// The value when all post values are added to startVal
    bool   polluted_;           // True if account data have changed
    int budget_[maxBudgetIdx];      // Holds a budget value for each month
    bool readDouble;
    bool closed_{false};            // Deleted by the user; kept only for its removed posts

public:
	Account(bool readDouble);
	Account(String name, int startVal=0);
	virtual ~Account();

	void addPost(Post *post);
	// Takes the post out of the account without deleting it
	Post* releasePost(Post *post);
	// Takes the post out of the account and deletes it
	void deletePost(Post *post);
	// Sets an active post's value, keeping the account's end value right
	void setPostValue(Post *post, int val);
	const int endValGet() const;
	const int startValGet() const;

	void nameSet(String name);
	void startValSet(int startVal);

	const String nameGet() const;
	const int size() const;           		// Returns total number of posts

    void checkPost(Post *post); // Checks specified post

    Post *postGet(int index) const ;
    const Post* FindPost(int transId, const Post* prevPost = 0) const;

    void checkAll();            // Checks every active post
    void removeChecked();

    bool isClosed() const { return closed_; }
    void setClosed(bool closed) { closed_ = closed; }

    // Removed posts (transaction history only - not part of any balance)
    int removedSize() const;
    Post* removedGet(int index) const;
    void addRemovedPost(Post *post);
    // Deletes removed posts whose transaction has no active or checked post
    // left (activeTransIds), and those without a transaction id (0).
    void purgeRemoved(const SortedSet<unsigned int>& activeTransIds);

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
