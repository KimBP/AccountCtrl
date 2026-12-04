/*
 * Post.h
 *
 *  Implement an post object suppost to hold one post in an account
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#ifndef POST_H_
#define POST_H_

#include "yaml.h"
//#include "includes.h"
#include "dateObj.h"
#include "Account.h"

class Account;

class Post {

	friend YAML::Emitter& operator << (YAML::Emitter& emitter, const Post* post);
	friend void operator >> (const YAML::Node& node, Post* post);

private:
	Account* acc;       // Account post belongs to
	String description; // Textual description of transaction
	String user;		// User doing the transaction
	int  value;		    // Amount of money add/removed - in cents
	bool   checked;		// Post is checked/verifyed
	dateObj date;		// Date of transaction
	bool readDouble;    // Temporary - while converting data representation from double to int
	unsigned int transId;  // Id of current transaction
	bool removed_;      // Removed from its account; kept only as transaction history.
	                    // Not stored per post: given by which list the post is in.

public:
	Post(bool readDouble=false);
	Post(int val, String desc, unsigned int transId, String user="", bool checked=false);
	virtual ~Post();

	Account& getAccount() const;
	void setAccount(Account* acc);
	void check(bool check=true);
	const bool isChecked() const;
	const int getValue() const;
	//const double getDblValue() const;
	const String getDesc() const ;
	const String getUser() const ;
	const dateObj& getDate() const;
    const unsigned int getTransId() const;

	void setValue(double val);
	void setValue(int val);
	void setDesc(String desc);
	void setUser(String user);
	void setDate(dateObj& date);
	void setTransId(unsigned int transId);
	bool isRemoved() const { return removed_; }
	void setRemoved(bool removed) { removed_ = removed; }
};


#endif /* POST_H_ */
