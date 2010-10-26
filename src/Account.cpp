/*
 * Account.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "Account.h"

Account::Account(String name, double startVal)
: name(name)
  , startVal(startVal)
  , endVal(startVal)
{
}

Account::~Account() {
}

void Account::addPost(Post *post) {
	postArr.add(post);
	endVal += post->getValue();
	DBG(name + T("endVal= ")+String(endVal,2));
}


void Account::checkPost(Post *post) {
	post->check();
}

double Account::endValGet() {
	return endVal;
}
double Account::startValGet() {
	return startVal;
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
