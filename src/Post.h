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

#include "includes.h"

class Post {
private:
	String description; // Textual description of transaction
	String user;		// User doing the transaction
	float  value;		// Amount of money add/removed
	bool   checked;		// Post is checked/verifyed

public:
	Post(float val, String desc, String user=T(""));
	virtual ~Post();

	void check();
	bool isChecked();
	float getValue();
	String getDesc();
	String getUser();

};

#endif /* POST_H_ */
