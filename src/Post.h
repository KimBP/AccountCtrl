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
	double  value;		// Amount of money add/removed
	bool   checked;		// Post is checked/verifyed

public:
	Post(double val, String desc, String user=T(""),bool checked=false);
	virtual ~Post();

	void check();
	bool isChecked();
	double getValue();
	String getDesc();
	String getUser();

};

#endif /* POST_H_ */
