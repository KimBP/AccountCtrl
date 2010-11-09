/*
 * Account.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "Account.h"

Account::Account()
: name(0)
  , startVal(0)
  , endVal(0)
  {}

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
}


void Account::checkPost(Post *post) {
	post->check();
}

const double Account::endValGet() const
{
	return endVal;
}
const double Account::startValGet() const
{
	return startVal;
}

const String Account::nameGet() const {
	return name;
}

const int Account::size() const {
	return postArr.size();
}


Post *Account::postGet(int index) const
{
	return postArr[index];
}

void Account::nameSet(String name)
{
	this->name = name;
}
void Account::startValSet(double startVal)
{
	this->startVal = startVal;
}

YAML::Emitter& operator << (YAML::Emitter& emitter, const Account& acc)
{
	DBG(T("Acco operator << #1"));
	emitter << YAML::BeginMap;
	emitter << YAML::Key <<  "Name";
	emitter << YAML::Value << acc.nameGet().toUTF8();
	emitter << YAML::Key << "StartVal";
	emitter << YAML::Value << acc.startValGet();
	if (acc.size() > 0)
	{
		emitter << YAML::Key << "Posts";
		emitter << YAML::Value;
		emitter << YAML::BeginSeq;
			for (int post = 0; post < acc.size(); post++)
			{
				emitter << acc.postGet(post);
			}
			emitter << YAML::EndSeq;
	}
	emitter << YAML::EndMap;
}

YAML::Emitter& operator << (YAML::Emitter& emitter, const Account* acc)
{
	DBG(T("Acco operator << #2"));
	emitter << YAML::BeginMap;
	emitter << YAML::Key <<  "Name";
	emitter << YAML::Value << acc->nameGet().toUTF8();
	emitter << YAML::Key << "StartVal";
	emitter << YAML::Value << acc->startValGet();
	if (acc->size() > 0)
	{
		emitter << YAML::Key << "Posts";
		emitter << YAML::Value;
		emitter << YAML::BeginSeq;
			for (int post = 0; post < acc->size(); post++)
			{
				DBG(T("Saving post ")+String(post));
				emitter << acc->postGet(post);
				DBG(T("Done"));
			}
			emitter << YAML::EndSeq;
	}
	emitter << YAML::EndMap;
	DBG(T("Acc operator << #2 done"));
}
/*
//void operator >> (const YAML::Node& node, Account& acc)
{
	String name;
	double startVal;

	DBG(T("Acco operator >> #1"));
	node["Account"] >> name;
	node["StartVal"] >> startVal;

//	Account acc = new acc(name,startVal);

}
*/

void operator >> (const YAML::Node& node, Account* acc)
{
	std::string name;
	double startVal;

	DBG(T("Acco operator >> #2"));
	node["Name"] >> name;
	DBG(T("Name streaming done:")+String(name.c_str()));
	node["StartVal"] >>startVal;
	DBG(T("Streaming done:"));

	acc->nameSet(name.c_str());
	acc->startValSet(startVal);
	DBG(T("Exiting acco operator >> #2"));

	if (node.FindValue("Posts"))
	{
		const YAML::Node& postNodes = node["Posts"];
		for(int i=0; i < postNodes.size();i++)
		{
			Post *post = new Post();
			postNodes[i] >> post;
			acc->addPost(post);
		}
	}
}


