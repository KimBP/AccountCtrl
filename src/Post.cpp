/*
 * Post.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "Post.h"

Post::~Post() {
	// TODO Auto-generated destructor stub
}

Post::Post(double val, String desc, String user, bool checked)
: checked(checked) {
	description = desc;
	this->user = user;
	value = val;
}

void Post::check(){
	checked=true;
};
bool Post::isChecked(){
	return checked;
};
double Post::getValue(){
	return value;
};

String Post::getDesc(){
	return description;
}

String Post::getUser() {
	return user;
}
