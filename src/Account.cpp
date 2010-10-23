/*
 * Account.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "Account.h"

Account::Account(String name, double startVal)
: name(name), startVal(startVal), startValUnchecked(0), endVal(0){
	// TODO Auto-generated constructor stub

}

Account::~Account() {
	// TODO Auto-generated destructor stub
}

void Account::addPost(Post *post) {
	postArr.add(post);
}
double Account::endValGet() {
	return endVal;
}
double Account::startValGet() {
	return startVal;
}
double Account::startValUncheckedGet() {
	return startValUnchecked;
}

String Account::nameGet() {
	return name;
}

int Account::size() {
	return postArr.size();
}

Post *Account::postGet(int index)
{
	postArr[index];
}
