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

class Post {
private:
	String description; // Textual description of transaction
	String user;		// User doing the transaction
	double  value;		// Amount of money add/removed
	bool   checked;		// Post is checked/verifyed

public:
	Post();
	Post(double val, String desc, String user=T(""),bool checked=false);
	virtual ~Post();

	void check();
	const bool isChecked() const;
	const double getValue() const;
	const String getDesc() const ;
	const String getUser() const ;
	void setValue(double val);
	void setDesc(String desc);
	void setUser(String user);


};

//YAML::Emitter& operator << (YAML::Emitter& emitter, const Post& post);
YAML::Emitter& operator << (YAML::Emitter& emitter, const Post* post);
void operator >> (const YAML::Node& node, Post* post);
#endif /* POST_H_ */
