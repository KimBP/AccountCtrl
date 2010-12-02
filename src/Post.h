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
#include "includes.h"
#include "dateObj.h"

class Post {
private:
	String description; // Textual description of transaction
	String user;		// User doing the transaction
	double  value;		// Amount of money add/removed
	bool   checked;		// Post is checked/verifyed
	dateObj date;		// Date of transaction

public:
	Post();
	Post(double val, String desc, String user=T(""),bool checked=false);
	virtual ~Post();

	void check(bool check=true);
	const bool isChecked() const;
	const double getValue() const;
	const String getDesc() const ;
	const String getUser() const ;
	const dateObj& getDate() const;

	void setValue(double val);
	void setDesc(String desc);
	void setUser(String user);
	void setDate(dateObj& date);
};

YAML::Emitter& operator << (YAML::Emitter& emitter, const Post* post);
void operator >> (const YAML::Node& node, Post* post);

#endif /* POST_H_ */
